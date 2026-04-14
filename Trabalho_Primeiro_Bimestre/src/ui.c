#include "ui.h"

/* Inicializa interface do usuario */
int inicializar_ui(EstadoUI *ui, RuntimeInterpretador *runtime) {
    if (!ui || !runtime) return 0;
    
    ui->runtime = runtime;
    ui->modo_atual = MODO_FONTE;
    ui->tela_limpa = 0;
    ui->mostrar_rodape = 1;
    
    limpar_tela();
    renderizar_interface(ui);
    
    return 1;
}

/* Loop principal da interface */
int executar_loop_principal(EstadoUI *ui) {
    if (!ui) return 0;
    
    int tecla;
    int continuar = 1;
    
    while (continuar) {
        /* Renderiza interface */
        renderizar_interface(ui);
        
        /* Aguarda entrada do usuario */
        tecla = obter_tecla_pressionada();
        
        /* Processa entrada */
        int resultado = processar_entrada(ui, tecla);
        
        if (resultado == 0) {
            continuar = 0; /* Sair */
        } else if (resultado == -1) {
            printf("Erro no processamento da entrada\n");
        }
    }
    
    return 1;
}

/* Processa entrada do usuario */
int processar_entrada(EstadoUI *ui, int tecla) {
    if (!ui) return -1;
    
    switch (tecla) {
        case TECLA_F7:
        case '7': /* Fallback para sistemas que não suportam teclas de função */
            return processar_f7_abrir(ui);
            
        case TECLA_F8:
        case '8':
            return processar_f8_executar(ui);
            
        case TECLA_F9:
        case '9':
            return processar_f9_memoria(ui);
            
        case TECLA_F10:
        case '0':
            return processar_f10_console(ui);
            
        case TECLA_ENTER:
            /* No modo execucao, ENTER avanca linha */
            if (ui->modo_atual == MODO_FONTE && ui->runtime->estado == ESTADO_PAUSADO) {
                return processar_f8_executar(ui);
            }
            return 1;
            
        case TECLA_ESC:
        case 'q':
        case 'Q':
            return 0; /* Sair */
            
        default:
            return 1; /* Ignora outras teclas */
    }
}

/* F7 - Abrir arquivo */
int processar_f7_abrir(EstadoUI *ui) {
    if (!ui) return -1;
    
    char *nome_arquivo = solicitar_nome_arquivo();
    
    if (nome_arquivo) {
        /* Finaliza runtime anterior se necessario */
        finalizar_runtime(ui->runtime);
        
        /* Reinicializa runtime */
        inicializar_runtime(ui->runtime);
        
        /* Carrega novo programa */
        if (carregar_programa_runtime(ui->runtime, nome_arquivo)) {
            ui->modo_atual = MODO_FONTE;
            printf("Arquivo carregado com sucesso: %s\n", nome_arquivo);
        } else {
            printf("Erro ao carregar arquivo: %s\n", nome_arquivo);
        }
        
        free(nome_arquivo);
    }
    
    return 1;
}

/* F8 - Executar passo */
int processar_f8_executar(EstadoUI *ui) {
    if (!ui || !ui->runtime) return -1;
    
    if (ui->runtime->estado == ESTADO_FINALIZADO) {
        printf("Programa ja foi finalizado.\n");
        return 1;
    }
    
    if (!ui->runtime->programa.primeira_linha) {
        printf("Nenhum programa carregado. Use F7 para abrir um arquivo.\n");
        return 1;
    }
    
    /* Executa um passo */
    if (executar_passo(ui->runtime)) {
        ui->modo_atual = MODO_FONTE;
    } else {
        printf("Programa finalizado.\n");
        definir_estado(ui->runtime, ESTADO_FINALIZADO);
    }
    
    return 1;
}

/* F9 - Mostrar memoria RAM */
int processar_f9_memoria(EstadoUI *ui) {
    if (!ui) return -1;
    
    ui->modo_atual = MODO_MEMORIA;
    return 1;
}

/* F10 - Mostrar console */
int processar_f10_console(EstadoUI *ui) {
    if (!ui) return -1;
    
    ui->modo_atual = MODO_CONSOLE;
    return 1;
}

/* Renderiza interface completa */
void renderizar_interface(EstadoUI *ui) {
    if (!ui) return;
    
    limpar_tela();
    
    switch (ui->modo_atual) {
        case MODO_FONTE:
            renderizar_fonte(ui);
            break;
        case MODO_MEMORIA:
            renderizar_memoria(ui);
            break;
        case MODO_CONSOLE:
            renderizar_console(ui);
            break;
    }
    
    if (ui->mostrar_rodape) {
        renderizar_rodape();
    }
}

/* Renderiza area do codigo fonte */
void renderizar_fonte(EstadoUI *ui) {
    if (!ui || !ui->runtime) return;
    
    char titulo[100];
    if (ui->runtime->programa.nome_arquivo) {
        snprintf(titulo, sizeof(titulo), " %s ", ui->runtime->programa.nome_arquivo);
    } else {
        strcpy(titulo, " Codigo Fonte ");
    }
    
    desenhar_borda(1, 1, LARGURA_FONTE, ALTURA_FONTE, titulo);
    
    /* Mostra linhas do codigo */
    LinhaCodigo *linha = ui->runtime->programa.primeira_linha;
    int linha_y = 3;
    int linhas_mostradas = 0;
    
    while (linha && linhas_mostradas < ALTURA_FONTE - 4) {
        char buffer_linha[200];
        
        int eh_atual = (linha == ui->runtime->linha_atual_execucao);
        int eh_executada = (linha == ui->runtime->programa.ultima_executada);
        
        formatar_linha_fonte(linha, buffer_linha, sizeof(buffer_linha), eh_atual, eh_executada);
        
        posicionar_cursor(2, linha_y);
        
        /* Destaca linha atual e ultima executada */
        if (eh_atual) {
            printf(">>> %s", buffer_linha);
        } else if (eh_executada) {
            printf("___ %s", buffer_linha);
        } else {
            printf("    %s", buffer_linha);
        }
        
        linha = linha->proxima;
        linha_y++;
        linhas_mostradas++;
    }
    
    /* Status na parte inferior */
    posicionar_cursor(2, ALTURA_FONTE - 1);
    printf("Estado: ");
    
    switch (ui->runtime->estado) {
        case ESTADO_PARADO: printf("PARADO"); break;
        case ESTADO_EXECUTANDO: printf("EXECUTANDO"); break;
        case ESTADO_PAUSADO: printf("PAUSADO"); break;
        case ESTADO_FINALIZADO: printf("FINALIZADO"); break;
        case ESTADO_ERRO: printf("ERRO"); break;
    }
    
    printf(" | Linha: %d/%d", ui->runtime->numero_linha_atual, ui->runtime->programa.total_linhas);
}

/* Renderiza memoria RAM (pilha) */
void renderizar_memoria(EstadoUI *ui) {
    if (!ui || !ui->runtime) return;
    
    desenhar_borda(1, 1, LARGURA_MEMORIA, ALTURA_MEMORIA, " Memoria RAM ");
    
    /* Cabecalho da tabela */
    posicionar_cursor(2, 3);
    printf("%-6s %-15s %-20s %-10s", "&", "Identificador", "Valor", "Ponteiro");
    posicionar_cursor(2, 4);
    printf("%-6s %-15s %-20s %-10s", "------", "-------------", "--------------------", "--------");
    
    /* Mostra pilha de frames */
    char buffer_memoria[50][100];
    int num_linhas_memoria = 0;
    
    formatar_pilha_memoria(ui->runtime, buffer_memoria, &num_linhas_memoria);
    
    int linha_y = 5;
    int i;
    for (i = 0; i < num_linhas_memoria && linha_y < ALTURA_MEMORIA - 2; i++) {
        posicionar_cursor(2, linha_y);
        printf("%s", buffer_memoria[i]);
        linha_y++;
    }
    
    if (num_linhas_memoria == 0) {
        posicionar_cursor(2, 6);
        printf("Nenhuma variavel na memoria");
    }
}

/* Renderiza console de saida */
void renderizar_console(EstadoUI *ui) {
    if (!ui || !ui->runtime) return;
    
    desenhar_borda(1, 1, LARGURA_CONSOLE, ALTURA_CONSOLE, " Console ");
    
    /* Mostra saida do console */
    if (ui->runtime->contexto.buffer_console) {
        char *buffer = ui->runtime->contexto.buffer_console;
        char *linha_inicio = buffer;
        int linha_y = 3;
        
        while (*linha_inicio && linha_y < ALTURA_CONSOLE - 2) {
            char *linha_fim = strchr(linha_inicio, '\n');
            
            posicionar_cursor(2, linha_y);
            
            if (linha_fim) {
                int tam_linha = linha_fim - linha_inicio;
                if (tam_linha > LARGURA_CONSOLE - 4) {
                    tam_linha = LARGURA_CONSOLE - 4;
                }
                printf("%.*s", tam_linha, linha_inicio);
                linha_inicio = linha_fim + 1;
            } else {
                int tam_linha = strlen(linha_inicio);
                if (tam_linha > LARGURA_CONSOLE - 4) {
                    tam_linha = LARGURA_CONSOLE - 4;
                }
                printf("%.*s", tam_linha, linha_inicio);
                break;
            }
            
            linha_y++;
        }
    } else {
        posicionar_cursor(2, 3);
        printf("Console vazio");
    }
}

/* Renderiza rodape com opcoes */
void renderizar_rodape() {
    posicionar_cursor(1, 24);
    printf("F7-Abrir  F8-Executar  F9-Memoria RAM  F10-Tela  ESC-Sair");
}

/* Funcoes auxiliares */
void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void posicionar_cursor(int x, int y) {
#ifdef _WIN32
    /* Windows */
    COORD coord;
    coord.X = x - 1;
    coord.Y = y - 1;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    /* Unix/Linux */
    printf("\033[%d;%dH", y, x);
#endif
}

void desenhar_borda(int x, int y, int largura, int altura, char *titulo) {
    int i;
    
    /* Linha superior */
    posicionar_cursor(x, y);
    printf("+");
    for (i = 1; i < largura - 1; i++) {
        if (titulo && i == 2) {
            printf("%s", titulo);
            i += strlen(titulo) - 1;
        } else {
            printf("-");
        }
    }
    printf("+");
    
    /* Linhas laterais */
    for (i = 1; i < altura - 1; i++) {
        posicionar_cursor(x, y + i);
        printf("|");
        posicionar_cursor(x + largura - 1, y + i);
        printf("|");
    }
    
    /* Linha inferior */
    posicionar_cursor(x, y + altura - 1);
    printf("+");
    for (i = 1; i < largura - 1; i++) {
        printf("-");
    }
    printf("+");
}

/* Formata linha do codigo fonte */
void formatar_linha_fonte(LinhaCodigo *linha, char *buffer, int tamanho_buffer, 
                         int eh_atual, int eh_executada) {
    if (!linha || !buffer) return;
    
    buffer[0] = '\0';
    
    NoToken *token = linha->tokens;
    while (token) {
        if (strlen(buffer) + strlen(token->token.valor) + 2 < tamanho_buffer) {
            if (strlen(buffer) > 0) {
                strcat(buffer, " ");
            }
            strcat(buffer, token->token.valor);
        }
        token = token->proximo;
    }
    
    /* Trunca se necessario */
    if (strlen(buffer) > LARGURA_FONTE - 8) {
        buffer[LARGURA_FONTE - 8] = '\0';
    }
}

/* Formata pilha de memoria */
void formatar_pilha_memoria(RuntimeInterpretador *runtime, char buffer[][100], int *num_linhas) {
    if (!runtime || !buffer || !num_linhas) return;
    
    *num_linhas = 0;
    
    Frame *frame = runtime->contexto.frame_atual;
    int endereco = 100;
    
    while (frame && *num_linhas < 50) {
        /* Endereco de retorno */
        if (frame->linha_retorno > 0) {
            snprintf(buffer[*num_linhas], 100, "%-6d %-15s %-20s [%d]", 
                    endereco, "[retorno]", "-", frame->linha_retorno);
            (*num_linhas)++;
            endereco += 4;
        }
        
        /* Variaveis do frame */
        Variavel *var = frame->variaveis;
        while (var && *num_linhas < 50) {
            char *valor_str = formatar_valor_para_string(&var->valor);
            char valor_truncado[21];
            
            if (valor_str) {
                strncpy(valor_truncado, valor_str, 20);
                valor_truncado[20] = '\0';
                free(valor_str);
            } else {
                strcpy(valor_truncado, "NULL");
            }
            
            snprintf(buffer[*num_linhas], 100, "%-6d %-15s %-20s NULL", 
                    endereco, var->nome, valor_truncado);
            (*num_linhas)++;
            endereco += 4;
            
            var = var->proxima;
        }
        
        frame = frame->anterior;
        
        if (frame && *num_linhas < 49) {
            strcpy(buffer[*num_linhas], "------  ------------- -------------------- --------");
            (*num_linhas)++;
        }
    }
}

/* Obtem tecla pressionada */
int obter_tecla_pressionada() {
#ifdef _WIN32
    return _getch();
#else
    return getchar();
#endif
}

/* Solicita nome do arquivo */
char* solicitar_nome_arquivo() {
    char *nome = (char*)malloc(256);
    
    limpar_tela();
    printf("Digite o nome do arquivo JavaScript (.js): ");
    
    if (fgets(nome, 256, stdin)) {
        /* Remove quebra de linha */
        int len = strlen(nome);
        if (len > 0 && nome[len-1] == '\n') {
            nome[len-1] = '\0';
        }
        
        return nome;
    }
    
    free(nome);
    return NULL;
}

/* Finaliza interface */
void finalizar_ui(EstadoUI *ui) {
    if (!ui) return;
    
    limpar_tela();
    printf("Interpretador JavaScript finalizado.\n");
    
    ui->runtime = NULL;
}
