#include "runtime.h"

/* Inicializa o runtime */
int inicializar_runtime(RuntimeInterpretador *runtime) {
    if (!runtime) return 0;
    
    /* Inicializa estruturas */
    runtime->programa.primeira_linha = NULL;
    runtime->programa.linha_atual = NULL;
    runtime->programa.ultima_executada = NULL;
    runtime->programa.total_linhas = 0;
    runtime->programa.nome_arquivo = NULL;
    
    if (!inicializar_contexto(&runtime->contexto)) return 0;
    
    runtime->estado = ESTADO_PARADO;
    runtime->linha_atual_execucao = NULL;
    runtime->numero_linha_atual = 1;
    runtime->funcoes_definidas = NULL;
    runtime->pilha_blocos = NULL;
    
    return 1;
}

/* Carrega programa no runtime */
int carregar_programa_runtime(RuntimeInterpretador *runtime, char *nome_arquivo) {
    if (!runtime || !nome_arquivo) return 0;
    
    if (!carregar_arquivo_js(&runtime->programa, nome_arquivo)) {
        printf("Erro ao carregar arquivo: %s\n", nome_arquivo);
        return 0;
    }
    
    /* Preprocessa o programa para mapear funcoes e blocos */
    if (!preprocessar_programa(runtime)) {
        printf("Erro no preprocessamento do programa\n");
        return 0;
    }
    
    /* Inicializa execucao na primeira linha */
    runtime->linha_atual_execucao = runtime->programa.primeira_linha;
    runtime->numero_linha_atual = 1;
    runtime->estado = ESTADO_PAUSADO;
    
    return 1;
}

/* Pre-processa programa para mapear funcoes */
int preprocessar_programa(RuntimeInterpretador *runtime) {
    if (!runtime || !runtime->programa.primeira_linha) return 0;
    
    return mapear_funcoes(runtime);
}

/* Mapeia todas as funcoes definidas no programa */
int mapear_funcoes(RuntimeInterpretador *runtime) {
    if (!runtime) return 0;
    
    LinhaCodigo *linha_atual = runtime->programa.primeira_linha;
    
    while (linha_atual) {
        if (linha_atual->tokens) {
            /* Parseia a linha para identificar declaracoes de funcao */
            Comando *cmd = parsear_linha(linha_atual->tokens, linha_atual->numero_linha);
            
            if (cmd && cmd->tipo == CMD_DECLARACAO_FUNCAO) {
                /* Encontra o fim da funcao (proximo '}' no mesmo nivel) */
                LinhaCodigo *linha_fim = encontrar_fim_funcao(linha_atual);
                
                if (linha_fim) {
                    registrar_funcao(runtime, cmd->identificador, cmd->parametros, 
                                   linha_atual, linha_fim);
                    
                    /* Registra funcao no contexto como valor */
                    Valor valor_funcao;
                    valor_funcao.tipo = VALOR_FUNCAO;
                    valor_funcao.dados.funcao.nome = (char*)malloc(strlen(cmd->identificador) + 1);
                    strcpy(valor_funcao.dados.funcao.nome, cmd->identificador);
                    valor_funcao.dados.funcao.parametros = duplicar_lista(cmd->parametros);
                    valor_funcao.dados.funcao.linha_inicio = linha_atual->numero_linha;
                    
                    definir_variavel(&runtime->contexto, cmd->identificador, valor_funcao);
                }
            }
            
            liberar_comando(cmd);
        }
        
        linha_atual = linha_atual->proxima;
    }
    
    return 1;
}

/* Encontra linha de fim de uma funcao */
LinhaCodigo* encontrar_fim_funcao(LinhaCodigo *linha_inicio) {
    if (!linha_inicio) return NULL;
    
    int nivel_chaves = 0;
    LinhaCodigo *linha_atual = linha_inicio->proxima; /* Pula linha da declaracao */
    
    while (linha_atual) {
        NoToken *token = linha_atual->tokens;
        
        while (token) {
            if (verificar_token_valor(token, "{")) {
                nivel_chaves++;
            } else if (verificar_token_valor(token, "}")) {
                nivel_chaves--;
                if (nivel_chaves == 0) {
                    return linha_atual;
                }
            }
            token = token->proximo;
        }
        
        linha_atual = linha_atual->proxima;
    }
    
    return NULL; /* Nao encontrou fim da funcao */
}

/* Registra uma funcao definida */
int registrar_funcao(RuntimeInterpretador *runtime, char *nome, ListaGen *parametros,
                     LinhaCodigo *inicio, LinhaCodigo *fim) {
    if (!runtime || !nome) return 0;
    
    struct funcao_definida *nova_funcao = (struct funcao_definida*)malloc(sizeof(struct funcao_definida));
    
    nova_funcao->nome = (char*)malloc(strlen(nome) + 1);
    strcpy(nova_funcao->nome, nome);
    nova_funcao->parametros = duplicar_lista(parametros);
    nova_funcao->linha_inicio = inicio;
    nova_funcao->linha_fim = fim;
    nova_funcao->proxima = runtime->funcoes_definidas;
    
    runtime->funcoes_definidas = nova_funcao;
    
    return 1;
}

/* Busca funcao definida */
struct funcao_definida* buscar_funcao(RuntimeInterpretador *runtime, char *nome) {
    if (!runtime || !nome) return NULL;
    
    struct funcao_definida *funcao = runtime->funcoes_definidas;
    
    while (funcao) {
        if (strcmp(funcao->nome, nome) == 0) {
            return funcao;
        }
        funcao = funcao->proxima;
    }
    
    return NULL;
}

/* Executa um passo do programa */
int executar_passo(RuntimeInterpretador *runtime) {
    if (!runtime || runtime->estado == ESTADO_FINALIZADO) return 0;
    
    if (runtime->estado == ESTADO_PARADO) {
        runtime->estado = ESTADO_EXECUTANDO;
    }
    
    int resultado = executar_linha_atual(runtime);
    
    if (!resultado || !avancar_para_proxima_linha(runtime)) {
        runtime->estado = ESTADO_FINALIZADO;
        return 0;
    }
    
    runtime->estado = ESTADO_PAUSADO;
    return 1;
}

/* Executa a linha atual */
int executar_linha_atual(RuntimeInterpretador *runtime) {
    if (!runtime || !runtime->linha_atual_execucao) return 0;
    
    /* Marca linha como executada */
    runtime->programa.ultima_executada = runtime->linha_atual_execucao;
    
    /* Parseia e executa comando */
    Comando *cmd = parsear_linha(runtime->linha_atual_execucao->tokens, 
                                 runtime->linha_atual_execucao->numero_linha);
    
    int resultado = 1;
    
    if (cmd) {
        switch (cmd->tipo) {
            case CMD_DECLARACAO_FUNCAO:
                /* Funcoes ja foram mapeadas no preprocessamento */
                resultado = 1;
                break;
            
            case CMD_CHAMADA_FUNCAO:
                resultado = processar_chamada_funcao(runtime, cmd);
                break;
            
            case CMD_RETURN:
                resultado = processar_return(runtime, cmd);
                break;
            
            default:
                resultado = executar_comando(cmd, &runtime->contexto);
                break;
        }
        
        liberar_comando(cmd);
    }
    
    return resultado;
}

/* Processa chamada de funcao */
int processar_chamada_funcao(RuntimeInterpretador *runtime, Comando *cmd) {
    if (!runtime || !cmd || !cmd->identificador) return 0;
    
    struct funcao_definida *funcao = buscar_funcao(runtime, cmd->identificador);
    
    if (!funcao) {
        printf("Funcao nao encontrada: %s\n", cmd->identificador);
        return 0;
    }
    
    /* Empilha frame para a funcao */
    int linha_retorno = runtime->numero_linha_atual + 1;
    empilhar_frame(&runtime->contexto, cmd->identificador, linha_retorno);
    
    /* Define parametros */
    if (cmd->parametros && funcao->parametros) {
        ListaGen *args = cmd->parametros;
        ListaGen *params = funcao->parametros;
        
        while (!eh_nula(args) && !eh_nula(params)) {
            ListaGen *arg_expr = obter_cabeca(args);
            ListaGen *param_nome = obter_cabeca(params);
            
            if (eh_atomo(param_nome)) {
                Valor valor_arg = avaliar_expressao(arg_expr, &runtime->contexto);
                definir_variavel(&runtime->contexto, param_nome->no.info, valor_arg);
            }
            
            args = obter_cauda(args);
            params = obter_cauda(params);
        }
    }
    
    /* Muda execucao para o inicio da funcao */
    runtime->linha_atual_execucao = funcao->linha_inicio->proxima; /* Pula declaracao */
    runtime->numero_linha_atual = runtime->linha_atual_execucao->numero_linha;
    
    return 1;
}

/* Processa return */
int processar_return(RuntimeInterpretador *runtime, Comando *cmd) {
    if (!runtime) return 0;
    
    /* Executa return no contexto */
    executar_return(cmd, &runtime->contexto);
    
    /* Obtem linha de retorno do frame atual */
    Frame *frame_atual = runtime->contexto.frame_atual;
    int linha_retorno = 1;
    
    if (frame_atual && frame_atual->linha_retorno > 0) {
        linha_retorno = frame_atual->linha_retorno;
    }
    
    /* Desempilha frame */
    desempilhar_frame(&runtime->contexto);
    
    /* Volta para linha de retorno */
    ir_para_linha(runtime, linha_retorno);
    
    return 1;
}

/* Navega para uma linha especifica */
int ir_para_linha(RuntimeInterpretador *runtime, int numero_linha) {
    if (!runtime || numero_linha < 1) return 0;
    
    runtime->linha_atual_execucao = obter_linha_numero(&runtime->programa, numero_linha);
    
    if (runtime->linha_atual_execucao) {
        runtime->numero_linha_atual = numero_linha;
        return 1;
    }
    
    return 0;
}

/* Avanca para proxima linha */
int avancar_para_proxima_linha(RuntimeInterpretador *runtime) {
    if (!runtime || !runtime->linha_atual_execucao) return 0;
    
    runtime->linha_atual_execucao = runtime->linha_atual_execucao->proxima;
    
    if (runtime->linha_atual_execucao) {
        runtime->numero_linha_atual = runtime->linha_atual_execucao->numero_linha;
        return 1;
    }
    
    return 0; /* Fim do programa */
}

/* Obtem linha atual */
LinhaCodigo* obter_linha_atual(RuntimeInterpretador *runtime) {
    return runtime ? runtime->linha_atual_execucao : NULL;
}

/* Obtem numero da linha atual */
int obter_numero_linha_atual(RuntimeInterpretador *runtime) {
    return runtime ? runtime->numero_linha_atual : 0;
}

/* Obtem estado */
EstadoInterpretador obter_estado(RuntimeInterpretador *runtime) {
    return runtime ? runtime->estado : ESTADO_ERRO;
}

/* Define estado */
void definir_estado(RuntimeInterpretador *runtime, EstadoInterpretador estado) {
    if (runtime) {
        runtime->estado = estado;
    }
}

/* Imprime estado do runtime para debug */
void imprimir_estado_runtime(RuntimeInterpretador *runtime) {
    if (!runtime) return;
    
    printf("\n=== Estado do Runtime ===\n");
    printf("Estado: ");
    
    switch (runtime->estado) {
        case ESTADO_PARADO: printf("PARADO"); break;
        case ESTADO_EXECUTANDO: printf("EXECUTANDO"); break;
        case ESTADO_PAUSADO: printf("PAUSADO"); break;
        case ESTADO_FINALIZADO: printf("FINALIZADO"); break;
        case ESTADO_ERRO: printf("ERRO"); break;
    }
    
    printf("\nLinha atual: %d\n", runtime->numero_linha_atual);
    printf("Total de linhas: %d\n", runtime->programa.total_linhas);
    
    if (runtime->programa.nome_arquivo) {
        printf("Arquivo: %s\n", runtime->programa.nome_arquivo);
    }
    
    /* Mostra funcoes definidas */
    printf("\nFuncoes definidas:\n");
    struct funcao_definida *func = runtime->funcoes_definidas;
    while (func) {
        printf("  - %s (linhas %d-%d)\n", func->nome, 
               func->linha_inicio->numero_linha,
               func->linha_fim->numero_linha);
        func = func->proxima;
    }
}

/* Imprime pilha de frames */
void imprimir_pilha_frames(RuntimeInterpretador *runtime) {
    if (!runtime) return;
    
    printf("\n=== Pilha de Frames ===\n");
    printf("%-5s %-15s %-20s %-10s\n", "&", "Identificador", "Valor", "Ponteiro");
    printf("%-5s %-15s %-20s %-10s\n", "---", "-------------", "-----", "--------");
    
    Frame *frame = runtime->contexto.frame_atual;
    int endereco = 100; /* Endereco simbolico */
    
    while (frame) {
        /* Endereco de retorno */
        if (frame->linha_retorno > 0) {
            printf("%-5d %-15s %-20s [%d]\n", endereco, "[retorno]", "-", frame->linha_retorno);
            endereco += 4;
        }
        
        /* Variaveis do frame */
        Variavel *var = frame->variaveis;
        while (var) {
            char valor_str[21];
            char *str_formatada = formatar_valor_para_string(&var->valor);
            
            if (str_formatada) {
                strncpy(valor_str, str_formatada, 20);
                valor_str[20] = '\0';
                free(str_formatada);
            } else {
                strcpy(valor_str, "NULL");
            }
            
            printf("%-5d %-15s %-20s NULL\n", endereco, var->nome, valor_str);
            endereco += 4;
            var = var->proxima;
        }
        
        frame = frame->anterior;
        if (frame) {
            printf("%-5s %-15s %-20s %-10s\n", "---", "-- Frame --", "-- Anterior --", "---");
        }
    }
    
    printf("\nTopo da pilha: endereco %d\n", endereco - 4);
}

/* Finaliza runtime */
void finalizar_runtime(RuntimeInterpretador *runtime) {
    if (!runtime) return;
    
    /* Libera programa */
    liberar_programa(&runtime->programa);
    
    /* Libera contexto */
    finalizar_contexto(&runtime->contexto);
    
    /* Libera funcoes definidas */
    struct funcao_definida *func = runtime->funcoes_definidas;
    while (func) {
        struct funcao_definida *proxima = func->proxima;
        free(func->nome);
        if (func->parametros) liberar_lista(func->parametros);
        free(func);
        func = proxima;
    }
    
    /* Libera blocos de controle */
    while (runtime->pilha_blocos) {
        desempilhar_bloco(runtime);
    }
    
    runtime->estado = ESTADO_PARADO;
}

/* Empilha bloco de controle */
int empilhar_bloco(RuntimeInterpretador *runtime, TipoComando tipo, LinhaCodigo *inicio) {
    if (!runtime || !inicio) return 0;
    
    struct bloco_controle *novo_bloco = (struct bloco_controle*)malloc(sizeof(struct bloco_controle));
    
    novo_bloco->tipo = tipo;
    novo_bloco->linha_inicio = inicio;
    novo_bloco->linha_fim = NULL;
    novo_bloco->linha_else = NULL;
    novo_bloco->condicao_verdadeira = 1;
    novo_bloco->anterior = runtime->pilha_blocos;
    
    runtime->pilha_blocos = novo_bloco;
    
    return 1;
}

/* Desempilha bloco de controle */
int desempilhar_bloco(RuntimeInterpretador *runtime) {
    if (!runtime || !runtime->pilha_blocos) return 0;
    
    struct bloco_controle *bloco_atual = runtime->pilha_blocos;
    runtime->pilha_blocos = bloco_atual->anterior;
    
    free(bloco_atual);
    
    return 1;
}

/* Obtem bloco atual */
struct bloco_controle* obter_bloco_atual(RuntimeInterpretador *runtime) {
    return runtime ? runtime->pilha_blocos : NULL;
}
