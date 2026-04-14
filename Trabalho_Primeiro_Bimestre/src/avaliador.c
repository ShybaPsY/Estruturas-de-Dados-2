#include "avaliador.h"

/* Inicializa contexto de execucao */
int inicializar_contexto(ContextoExecucao *ctx) {
    if (!ctx) return 0;
    
    pilha_inicializar(&ctx->pilha_frames);
    ctx->frame_atual = NULL;
    ctx->valor_retorno = criar_valor_indefinido();
    ctx->tem_retorno = 0;
    ctx->buffer_console = NULL;
    ctx->tamanho_buffer_console = 0;
    
    /* Cria frame global */
    return empilhar_frame(ctx, "global", 0);
}

/* Executa um comando */
int executar_comando(Comando *cmd, ContextoExecucao *ctx) {
    if (!cmd || !ctx) return 0;
    
    switch (cmd->tipo) {
        case CMD_DECLARACAO_VAR:
            return executar_declaracao_var(cmd, ctx);
        case CMD_ATRIBUICAO:
            return executar_atribuicao(cmd, ctx);
        case CMD_CHAMADA_FUNCAO:
            return executar_chamada_funcao(cmd, ctx);
        case CMD_RETURN:
            return executar_return(cmd, ctx);
        case CMD_CONSOLE_LOG:
            return executar_console_log(cmd, ctx);
        case CMD_VAZIO:
        case CMD_BLOCO_INICIO:
        case CMD_BLOCO_FIM:
            return 1; /* Comandos que nao fazem nada */
        default:
            printf("Comando nao implementado: %d\n", cmd->tipo);
            return 0;
    }
}

/* Executa declaracao de variavel */
int executar_declaracao_var(Comando *cmd, ContextoExecucao *ctx) {
    if (!cmd || !cmd->identificador || !ctx) return 0;
    
    Valor valor;
    
    if (cmd->expressao) {
        valor = avaliar_expressao(cmd->expressao, ctx);
    } else {
        valor = criar_valor_indefinido();
    }
    
    return definir_variavel(ctx, cmd->identificador, valor);
}

/* Executa atribuicao */
int executar_atribuicao(Comando *cmd, ContextoExecucao *ctx) {
    if (!cmd || !cmd->identificador || !ctx) return 0;
    
    Valor valor = avaliar_expressao(cmd->expressao, ctx);
    return definir_variavel(ctx, cmd->identificador, valor);
}

/* Executa chamada de funcao */
int executar_chamada_funcao(Comando *cmd, ContextoExecucao *ctx) {
    if (!cmd || !cmd->identificador || !ctx) return 0;
    
    /* Busca funcao no contexto */
    Valor *funcao = obter_variavel(ctx, cmd->identificador);
    
    if (!funcao || funcao->tipo != VALOR_FUNCAO) {
        printf("Funcao nao encontrada: %s\n", cmd->identificador);
        return 0;
    }
    
    /* Cria novo frame para a funcao */
    empilhar_frame(ctx, cmd->identificador, 0); /* linha_retorno sera definida depois */
    
    /* Processa argumentos */
    if (cmd->parametros && funcao->dados.funcao.parametros) {
        ListaGen *args = cmd->parametros;
        ListaGen *params = funcao->dados.funcao.parametros;
        
        while (!eh_nula(args) && !eh_nula(params)) {
            ListaGen *arg_expr = obter_cabeca(args);
            ListaGen *param_nome = obter_cabeca(params);
            
            if (eh_atomo(param_nome)) {
                Valor valor_arg = avaliar_expressao(arg_expr, ctx);
                definir_variavel(ctx, param_nome->no.info, valor_arg);
            }
            
            args = obter_cauda(args);
            params = obter_cauda(params);
        }
    }
    
    return 1; /* Sucesso - execucao continua na linha da funcao */
}

/* Executa return */
int executar_return(Comando *cmd, ContextoExecucao *ctx) {
    if (!ctx) return 0;
    
    if (cmd && cmd->expressao) {
        ctx->valor_retorno = avaliar_expressao(cmd->expressao, ctx);
    } else {
        ctx->valor_retorno = criar_valor_indefinido();
    }
    
    ctx->tem_retorno = 1;
    return 1;
}

/* Executa console.log */
int executar_console_log(Comando *cmd, ContextoExecucao *ctx) {
    if (!ctx) return 0;
    
    char buffer_linha[1000] = "";
    int primeira_arg = 1;
    
    if (cmd->parametros) {
        ListaGen *args = cmd->parametros;
        
        while (!eh_nula(args)) {
            if (!primeira_arg) strcat(buffer_linha, " ");
            
            ListaGen *arg = obter_cabeca(args);
            Valor valor = avaliar_expressao(arg, ctx);
            char *str_valor = formatar_valor_para_string(&valor);
            
            if (str_valor) {
                strcat(buffer_linha, str_valor);
                free(str_valor);
            }
            
            primeira_arg = 0;
            args = obter_cauda(args);
        }
    }
    
    strcat(buffer_linha, "\n");
    adicionar_ao_console(ctx, buffer_linha);
    
    return 1;
}

/* Avalia expressao */
Valor avaliar_expressao(ListaGen *expr, ContextoExecucao *ctx) {
    if (!expr || !ctx) return criar_valor_indefinido();
    
    if (eh_atomo(expr)) {
        char *str_expr = expr->no.info;
        
        /* Verifica se eh numero */
        if (eh_numero_string(str_expr)) {
            return criar_valor_numero(converter_para_numero(str_expr));
        }
        
        /* Verifica se eh string (entre aspas) */
        if ((str_expr[0] == '"' || str_expr[0] == '\'') && 
            str_expr[strlen(str_expr)-1] == str_expr[0]) {
            
            /* Remove aspas */
            int len = strlen(str_expr);
            char *str_sem_aspas = (char*)malloc(len - 1);
            strncpy(str_sem_aspas, str_expr + 1, len - 2);
            str_sem_aspas[len - 2] = '\0';
            
            Valor val = criar_valor_string(str_sem_aspas);
            free(str_sem_aspas);
            return val;
        }
        
        /* Verifica se eh variavel */
        Valor *var = obter_variavel(ctx, str_expr);
        if (var) {
            return copiar_valor(var);
        }
        
        /* Tenta avaliar como expressao aritmetica */
        return avaliar_expressao_aritmetica(str_expr, ctx);
    }
    
    return criar_valor_indefinido();
}

/* Avalia expressao aritmetica */
Valor avaliar_expressao_aritmetica(char *expressao, ContextoExecucao *ctx) {
    if (!expressao) return criar_valor_indefinido();
    
    /* Implementacao simples usando duas pilhas */
    Pilha pilha_valores, pilha_operadores;
    pilha_inicializar(&pilha_valores);
    pilha_inicializar(&pilha_operadores);
    
    /* Para simplicidade, avalia expressoes basicas */
    /* Esta eh uma implementacao simplificada */
    
    int i = 0;
    int len = strlen(expressao);
    
    while (i < len) {
        /* Pula espacos */
        while (i < len && isspace(expressao[i])) i++;
        if (i >= len) break;
        
        /* Le numero */
        if (isdigit(expressao[i])) {
            double num = 0;
            while (i < len && (isdigit(expressao[i]) || expressao[i] == '.')) {
                if (expressao[i] == '.') {
                    i++;
                    double frac = 0.1;
                    while (i < len && isdigit(expressao[i])) {
                        num += (expressao[i] - '0') * frac;
                        frac *= 0.1;
                        i++;
                    }
                    break;
                } else {
                    num = num * 10 + (expressao[i] - '0');
                    i++;
                }
            }
            
            double *valor_num = (double*)malloc(sizeof(double));
            *valor_num = num;
            pilha_empilhar(&pilha_valores, valor_num);
        }
        /* Le operador */
        else if (strchr("+-*/%", expressao[i])) {
            char *op = (char*)malloc(2);
            op[0] = expressao[i];
            op[1] = '\0';
            pilha_empilhar(&pilha_operadores, op);
            i++;
        }
        /* Pula outros caracteres */
        else {
            i++;
        }
    }
    
    /* Processa operadores */
    while (!pilha_vazia(&pilha_operadores)) {
        char *op = (char*)pilha_desempilhar(&pilha_operadores);
        double *b = (double*)pilha_desempilhar(&pilha_valores);
        double *a = (double*)pilha_desempilhar(&pilha_valores);
        
        if (a && b && op) {
            double resultado = calcular_operacao(*a, *b, op);
            double *res = (double*)malloc(sizeof(double));
            *res = resultado;
            pilha_empilhar(&pilha_valores, res);
            
            free(a);
            free(b);
            free(op);
        }
    }
    
    /* Obtem resultado */
    Valor resultado = criar_valor_indefinido();
    if (!pilha_vazia(&pilha_valores)) {
        double *res = (double*)pilha_desempilhar(&pilha_valores);
        if (res) {
            resultado = criar_valor_numero(*res);
            free(res);
        }
    }
    
    /* Limpa pilhas */
    while (!pilha_vazia(&pilha_valores)) {
        double *val = (double*)pilha_desempilhar(&pilha_valores);
        if (val) free(val);
    }
    while (!pilha_vazia(&pilha_operadores)) {
        char *op = (char*)pilha_desempilhar(&pilha_operadores);
        if (op) free(op);
    }
    
    return resultado;
}

/* Calcula operacao */
double calcular_operacao(double a, double b, char *operador) {
    if (!operador) return 0.0;
    
    switch (operador[0]) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return b != 0.0 ? a / b : 0.0;
        case '%': return b != 0.0 ? fmod(a, b) : 0.0;
        default: return 0.0;
    }
}

/* Funcoes de valores */
Valor criar_valor_numero(double numero) {
    Valor val;
    val.tipo = VALOR_NUMERO;
    val.dados.numero = numero;
    return val;
}

Valor criar_valor_string(char *string) {
    Valor val;
    val.tipo = VALOR_STRING;
    val.dados.string = (char*)malloc(strlen(string) + 1);
    strcpy(val.dados.string, string);
    return val;
}

Valor criar_valor_array(ListaGen *array) {
    Valor val;
    val.tipo = VALOR_ARRAY;
    val.dados.array = duplicar_lista(array);
    return val;
}

Valor criar_valor_indefinido() {
    Valor val;
    val.tipo = VALOR_INDEFINIDO;
    return val;
}

void liberar_valor(Valor *valor) {
    if (!valor) return;
    
    if (valor->tipo == VALOR_STRING && valor->dados.string) {
        free(valor->dados.string);
    } else if (valor->tipo == VALOR_ARRAY && valor->dados.array) {
        liberar_lista(valor->dados.array);
    } else if (valor->tipo == VALOR_FUNCAO && valor->dados.funcao.nome) {
        free(valor->dados.funcao.nome);
        if (valor->dados.funcao.parametros) {
            liberar_lista(valor->dados.funcao.parametros);
        }
    }
}

Valor copiar_valor(Valor *original) {
    if (!original) return criar_valor_indefinido();
    
    Valor copia;
    copia.tipo = original->tipo;
    
    switch (original->tipo) {
        case VALOR_NUMERO:
            copia.dados.numero = original->dados.numero;
            break;
        case VALOR_STRING:
            copia.dados.string = (char*)malloc(strlen(original->dados.string) + 1);
            strcpy(copia.dados.string, original->dados.string);
            break;
        case VALOR_ARRAY:
            copia.dados.array = duplicar_lista(original->dados.array);
            break;
        case VALOR_FUNCAO:
            copia.dados.funcao.nome = (char*)malloc(strlen(original->dados.funcao.nome) + 1);
            strcpy(copia.dados.funcao.nome, original->dados.funcao.nome);
            copia.dados.funcao.parametros = duplicar_lista(original->dados.funcao.parametros);
            copia.dados.funcao.linha_inicio = original->dados.funcao.linha_inicio;
            break;
        default:
            break;
    }
    
    return copia;
}

/* Funcoes de variaveis */
int definir_variavel(ContextoExecucao *ctx, char *nome, Valor valor) {
    if (!ctx || !nome || !ctx->frame_atual) return 0;
    
    /* Procura variavel existente no frame atual */
    Variavel *var = ctx->frame_atual->variaveis;
    while (var) {
        if (strcmp(var->nome, nome) == 0) {
            liberar_valor(&var->valor);
            var->valor = copiar_valor(&valor);
            return 1;
        }
        var = var->proxima;
    }
    
    /* Cria nova variavel */
    Variavel *nova_var = (Variavel*)malloc(sizeof(Variavel));
    nova_var->nome = (char*)malloc(strlen(nome) + 1);
    strcpy(nova_var->nome, nome);
    nova_var->valor = copiar_valor(&valor);
    nova_var->proxima = ctx->frame_atual->variaveis;
    ctx->frame_atual->variaveis = nova_var;
    
    return 1;
}

Valor* obter_variavel(ContextoExecucao *ctx, char *nome) {
    if (!ctx || !nome) return NULL;
    
    Frame *frame = ctx->frame_atual;
    
    /* Busca do frame atual ate o global */
    while (frame) {
        Variavel *var = frame->variaveis;
        while (var) {
            if (strcmp(var->nome, nome) == 0) {
                return &var->valor;
            }
            var = var->proxima;
        }
        frame = frame->anterior;
    }
    
    return NULL;
}

/* Funcoes de frames */
int empilhar_frame(ContextoExecucao *ctx, char *nome_funcao, int linha_retorno) {
    if (!ctx) return 0;
    
    Frame *novo_frame = (Frame*)malloc(sizeof(Frame));
    novo_frame->nome_funcao = (char*)malloc(strlen(nome_funcao) + 1);
    strcpy(novo_frame->nome_funcao, nome_funcao);
    novo_frame->variaveis = NULL;
    novo_frame->linha_retorno = linha_retorno;
    novo_frame->anterior = ctx->frame_atual;
    
    ctx->frame_atual = novo_frame;
    pilha_empilhar(&ctx->pilha_frames, novo_frame);
    
    return 1;
}

int desempilhar_frame(ContextoExecucao *ctx) {
    if (!ctx || pilha_vazia(&ctx->pilha_frames)) return 0;
    
    Frame *frame_removido = (Frame*)pilha_desempilhar(&ctx->pilha_frames);
    
    if (frame_removido) {
        /* Libera variaveis do frame */
        Variavel *var = frame_removido->variaveis;
        while (var) {
            Variavel *proxima = var->proxima;
            free(var->nome);
            liberar_valor(&var->valor);
            free(var);
            var = proxima;
        }
        
        free(frame_removido->nome_funcao);
        ctx->frame_atual = frame_removido->anterior;
        free(frame_removido);
    }
    
    return 1;
}

/* Funcoes auxiliares */
int eh_numero_string(char *str) {
    if (!str || *str == '\0') return 0;
    
    int i = 0;
    int pontos = 0;
    
    if (str[0] == '-') i = 1; /* Permite numeros negativos */
    
    while (str[i]) {
        if (str[i] == '.') {
            pontos++;
            if (pontos > 1) return 0;
        } else if (!isdigit(str[i])) {
            return 0;
        }
        i++;
    }
    
    return i > (str[0] == '-' ? 1 : 0); /* Pelo menos um digito */
}

double converter_para_numero(char *str) {
    return str ? atof(str) : 0.0;
}

char* formatar_valor_para_string(Valor *valor) {
    if (!valor) return NULL;
    
    char *str = (char*)malloc(100);
    
    switch (valor->tipo) {
        case VALOR_NUMERO:
            snprintf(str, 100, "%.6g", valor->dados.numero);
            break;
        case VALOR_STRING:
            free(str);
            str = (char*)malloc(strlen(valor->dados.string) + 1);
            strcpy(str, valor->dados.string);
            break;
        case VALOR_ARRAY:
            strcpy(str, "[Array]");
            break;
        case VALOR_FUNCAO:
            strcpy(str, "[Function]");
            break;
        default:
            strcpy(str, "undefined");
            break;
    }
    
    return str;
}

void adicionar_ao_console(ContextoExecucao *ctx, char *texto) {
    if (!ctx || !texto) return;
    
    int len_texto = strlen(texto);
    
    if (!ctx->buffer_console) {
        ctx->buffer_console = (char*)malloc(len_texto + 1);
        strcpy(ctx->buffer_console, texto);
        ctx->tamanho_buffer_console = len_texto;
    } else {
        int novo_tamanho = ctx->tamanho_buffer_console + len_texto + 1;
        ctx->buffer_console = (char*)realloc(ctx->buffer_console, novo_tamanho);
        strcat(ctx->buffer_console, texto);
        ctx->tamanho_buffer_console += len_texto;
    }
}

void finalizar_contexto(ContextoExecucao *ctx) {
    if (!ctx) return;
    
    /* Libera todos os frames */
    while (!pilha_vazia(&ctx->pilha_frames)) {
        desempilhar_frame(ctx);
    }
    
    /* Libera buffer do console */
    if (ctx->buffer_console) {
        free(ctx->buffer_console);
        ctx->buffer_console = NULL;
    }
    
    liberar_valor(&ctx->valor_retorno);
}
