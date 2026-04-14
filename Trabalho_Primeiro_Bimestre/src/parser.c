#include "parser.h"

/* Parseia uma linha de tokens */
Comando* parsear_linha(NoToken *tokens, int numero_linha) {
    if (!tokens) return NULL;
    
    NoToken *token_atual = tokens;
    
    /* Verifica se a linha eh vazia ou so tem espacos */
    if (!token_atual) {
        Comando *cmd = (Comando*)malloc(sizeof(Comando));
        cmd->tipo = CMD_VAZIO;
        cmd->linha_origem = numero_linha;
        cmd->identificador = NULL;
        cmd->parametros = NULL;
        cmd->expressao = NULL;
        cmd->corpo = NULL;
        cmd->proximo = NULL;
        return cmd;
    }
    
    /* Identifica o tipo de comando pela primeira palavra */
    if (verificar_token_valor(token_atual, "let")) {
        return parsear_declaracao_variavel(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "function")) {
        return parsear_declaracao_funcao(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "return")) {
        return parsear_return(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "if")) {
        return parsear_if(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "else")) {
        Comando *cmd = (Comando*)malloc(sizeof(Comando));
        cmd->tipo = CMD_ELSE;
        cmd->linha_origem = numero_linha;
        cmd->identificador = NULL;
        cmd->parametros = NULL;
        cmd->expressao = NULL;
        cmd->corpo = NULL;
        cmd->proximo = NULL;
        return cmd;
    }
    else if (verificar_token_valor(token_atual, "while")) {
        return parsear_while(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "do")) {
        return parsear_do_while(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "for")) {
        return parsear_for(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "console")) {
        return parsear_console_log(&token_atual, numero_linha);
    }
    else if (verificar_token_valor(token_atual, "{")) {
        Comando *cmd = (Comando*)malloc(sizeof(Comando));
        cmd->tipo = CMD_BLOCO_INICIO;
        cmd->linha_origem = numero_linha;
        cmd->identificador = NULL;
        cmd->parametros = NULL;
        cmd->expressao = NULL;
        cmd->corpo = NULL;
        cmd->proximo = NULL;
        return cmd;
    }
    else if (verificar_token_valor(token_atual, "}")) {
        Comando *cmd = (Comando*)malloc(sizeof(Comando));
        cmd->tipo = CMD_BLOCO_FIM;
        cmd->linha_origem = numero_linha;
        cmd->identificador = NULL;
        cmd->parametros = NULL;
        cmd->expressao = NULL;
        cmd->corpo = NULL;
        cmd->proximo = NULL;
        return cmd;
    }
    else if (token_atual->token.tipo == TOKEN_IDENTIFICADOR) {
        /* Pode ser atribuicao ou chamada de funcao */
        NoToken *segundo_token = token_atual->proximo;
        
        if (segundo_token && verificar_token_valor(segundo_token, "=")) {
            return parsear_atribuicao(&token_atual, numero_linha);
        }
        else if (segundo_token && verificar_token_valor(segundo_token, "(")) {
            return parsear_chamada_funcao(&token_atual, numero_linha);
        }
    }
    
    /* Se nao reconheceu, trata como expressao generica */
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_EXPRESSAO;
    cmd->linha_origem = numero_linha;
    cmd->identificador = NULL;
    cmd->parametros = NULL;
    cmd->expressao = parsear_expressao(&token_atual);
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    return cmd;
}

/* Parseia declaracao de variavel: let x = valor; */
Comando* parsear_declaracao_variavel(NoToken **tokens, int linha) {
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_DECLARACAO_VAR;
    cmd->linha_origem = linha;
    cmd->parametros = NULL;
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    /* Pula 'let' */
    avancar_token(tokens);
    
    /* Obtem nome da variavel */
    if (*tokens && (*tokens)->token.tipo == TOKEN_IDENTIFICADOR) {
        cmd->identificador = (char*)malloc(strlen((*tokens)->token.valor) + 1);
        strcpy(cmd->identificador, (*tokens)->token.valor);
        avancar_token(tokens);
    } else {
        cmd->identificador = NULL;
    }
    
    /* Verifica se tem inicializacao */
    if (*tokens && verificar_token_valor(*tokens, "=")) {
        avancar_token(tokens); /* Pula '=' */
        cmd->expressao = parsear_expressao(tokens);
    } else {
        cmd->expressao = NULL;
    }
    
    return cmd;
}

/* Parseia atribuicao: x = valor; */
Comando* parsear_atribuicao(NoToken **tokens, int linha) {
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_ATRIBUICAO;
    cmd->linha_origem = linha;
    cmd->parametros = NULL;
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    /* Obtem nome da variavel */
    if (*tokens && (*tokens)->token.tipo == TOKEN_IDENTIFICADOR) {
        cmd->identificador = (char*)malloc(strlen((*tokens)->token.valor) + 1);
        strcpy(cmd->identificador, (*tokens)->token.valor);
        avancar_token(tokens);
    } else {
        cmd->identificador = NULL;
    }
    
    /* Pula '=' */
    if (*tokens && verificar_token_valor(*tokens, "=")) {
        avancar_token(tokens);
    }
    
    /* Parseia expressao */
    cmd->expressao = parsear_expressao(tokens);
    
    return cmd;
}

/* Parseia declaracao de funcao */
Comando* parsear_declaracao_funcao(NoToken **tokens, int linha) {
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_DECLARACAO_FUNCAO;
    cmd->linha_origem = linha;
    cmd->expressao = NULL;
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    /* Pula 'function' */
    avancar_token(tokens);
    
    /* Obtem nome da funcao */
    if (*tokens && (*tokens)->token.tipo == TOKEN_IDENTIFICADOR) {
        cmd->identificador = (char*)malloc(strlen((*tokens)->token.valor) + 1);
        strcpy(cmd->identificador, (*tokens)->token.valor);
        avancar_token(tokens);
    } else {
        cmd->identificador = NULL;
    }
    
    /* Parseia parametros entre parenteses */
    if (*tokens && verificar_token_valor(*tokens, "(")) {
        avancar_token(tokens); /* Pula '(' */
        
        ListaGen *lista_parametros = NULL;
        ListaGen *ultimo_param = NULL;
        
        while (*tokens && !verificar_token_valor(*tokens, ")")) {
            if ((*tokens)->token.tipo == TOKEN_IDENTIFICADOR) {
                ListaGen *param = criar_no_terminal((*tokens)->token.valor);
                
                if (!lista_parametros) {
                    lista_parametros = cons(param, NULL);
                    ultimo_param = lista_parametros;
                } else {
                    ListaGen *novo_param = cons(param, NULL);
                    ultimo_param = inserir_no_fim(ultimo_param, param);
                }
                
                avancar_token(tokens);
            }
            
            /* Pula virgulas */
            if (*tokens && verificar_token_valor(*tokens, ",")) {
                avancar_token(tokens);
            }
        }
        
        cmd->parametros = lista_parametros;
        
        /* Pula ')' */
        if (*tokens && verificar_token_valor(*tokens, ")")) {
            avancar_token(tokens);
        }
    }
    
    return cmd;
}

/* Parseia chamada de funcao */
Comando* parsear_chamada_funcao(NoToken **tokens, int linha) {
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_CHAMADA_FUNCAO;
    cmd->linha_origem = linha;
    cmd->expressao = NULL;
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    /* Obtem nome da funcao */
    if (*tokens && (*tokens)->token.tipo == TOKEN_IDENTIFICADOR) {
        cmd->identificador = (char*)malloc(strlen((*tokens)->token.valor) + 1);
        strcpy(cmd->identificador, (*tokens)->token.valor);
        avancar_token(tokens);
    } else {
        cmd->identificador = NULL;
    }
    
    /* Parseia argumentos */
    if (*tokens && verificar_token_valor(*tokens, "(")) {
        avancar_token(tokens); /* Pula '(' */
        
        ListaGen *lista_args = NULL;
        
        while (*tokens && !verificar_token_valor(*tokens, ")")) {
            ListaGen *arg = parsear_expressao(tokens);
            if (arg) {
                if (!lista_args) {
                    lista_args = cons(arg, NULL);
                } else {
                    lista_args = inserir_no_fim(lista_args, arg);
                }
            }
            
            /* Pula virgulas */
            if (*tokens && verificar_token_valor(*tokens, ",")) {
                avancar_token(tokens);
            }
        }
        
        cmd->parametros = lista_args;
        
        /* Pula ')' */
        if (*tokens && verificar_token_valor(*tokens, ")")) {
            avancar_token(tokens);
        }
    }
    
    return cmd;
}

/* Parseia comando return */
Comando* parsear_return(NoToken **tokens, int linha) {
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_RETURN;
    cmd->linha_origem = linha;
    cmd->identificador = NULL;
    cmd->parametros = NULL;
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    /* Pula 'return' */
    avancar_token(tokens);
    
    /* Parseia expressao de retorno */
    cmd->expressao = parsear_expressao(tokens);
    
    return cmd;
}

/* Parseia console.log */
Comando* parsear_console_log(NoToken **tokens, int linha) {
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->tipo = CMD_CONSOLE_LOG;
    cmd->linha_origem = linha;
    cmd->identificador = NULL;
    cmd->expressao = NULL;
    cmd->corpo = NULL;
    cmd->proximo = NULL;
    
    /* Pula 'console' */
    avancar_token(tokens);
    
    /* Pula '.' */
    if (*tokens && verificar_token_valor(*tokens, ".")) {
        avancar_token(tokens);
    }
    
    /* Pula 'log' */
    if (*tokens && verificar_token_valor(*tokens, "log")) {
        avancar_token(tokens);
    }
    
    /* Parseia argumentos */
    if (*tokens && verificar_token_valor(*tokens, "(")) {
        avancar_token(tokens); /* Pula '(' */
        
        ListaGen *lista_args = NULL;
        
        while (*tokens && !verificar_token_valor(*tokens, ")")) {
            ListaGen *arg = parsear_expressao(tokens);
            if (arg) {
                if (!lista_args) {
                    lista_args = cons(arg, NULL);
                } else {
                    lista_args = inserir_no_fim(lista_args, arg);
                }
            }
            
            /* Pula virgulas */
            if (*tokens && verificar_token_valor(*tokens, ",")) {
                avancar_token(tokens);
            }
        }
        
        cmd->parametros = lista_args;
        
        /* Pula ')' */
        if (*tokens && verificar_token_valor(*tokens, ")")) {
            avancar_token(tokens);
        }
    }
    
    return cmd;
}

/* Parseia expressao simples para lista generalizada */
ListaGen* parsear_expressao(NoToken **tokens) {
    if (!*tokens) return NULL;
    
    /* Para simplicidade, converte tokens em string e usa parser de expressoes */
    char expressao_str[1000] = "";
    int pos = 0;
    
    while (*tokens && !verificar_token_valor(*tokens, ";") && 
           !verificar_token_valor(*tokens, ")") && !verificar_token_valor(*tokens, ",")) {
        
        if (pos > 0) strcat(expressao_str, " ");
        strcat(expressao_str, (*tokens)->token.valor);
        pos++;
        avancar_token(tokens);
    }
    
    return parsear_expressao_string(expressao_str);
}

/* Converte string de expressao para lista generalizada */
ListaGen* parsear_expressao_string(char *expr_str) {
    if (!expr_str || strlen(expr_str) == 0) return NULL;
    
    /* Implementacao simples - cria no terminal com a expressao */
    return criar_no_terminal(expr_str);
}

/* Funcoes auxiliares */
NoToken* avancar_token(NoToken **tokens) {
    if (*tokens) {
        NoToken *atual = *tokens;
        *tokens = (*tokens)->proximo;
        return atual;
    }
    return NULL;
}

char* obter_valor_token(NoToken *token) {
    return token ? token->token.valor : NULL;
}

int verificar_token_tipo(NoToken *token, TipoToken tipo) {
    return token && token->token.tipo == tipo;
}

int verificar_token_valor(NoToken *token, char *valor) {
    return token && token->token.valor && strcmp(token->token.valor, valor) == 0;
}

/* Libera comando */
void liberar_comando(Comando *cmd) {
    if (!cmd) return;
    
    if (cmd->identificador) free(cmd->identificador);
    if (cmd->parametros) liberar_lista(cmd->parametros);
    if (cmd->expressao) liberar_lista(cmd->expressao);
    if (cmd->corpo) liberar_comando(cmd->corpo);
    if (cmd->proximo) liberar_comando(cmd->proximo);
    
    free(cmd);
}

/* Imprime comando para debug */
void imprimir_comando(Comando *cmd) {
    if (!cmd) return;
    
    printf("Linha %d: ", cmd->linha_origem);
    
    switch (cmd->tipo) {
        case CMD_DECLARACAO_VAR:
            printf("DECLARACAO VAR: %s", cmd->identificador ? cmd->identificador : "NULL");
            break;
        case CMD_ATRIBUICAO:
            printf("ATRIBUICAO: %s = ", cmd->identificador ? cmd->identificador : "NULL");
            if (cmd->expressao) imprimir_lista(cmd->expressao);
            break;
        case CMD_DECLARACAO_FUNCAO:
            printf("FUNCAO: %s", cmd->identificador ? cmd->identificador : "NULL");
            break;
        case CMD_CHAMADA_FUNCAO:
            printf("CHAMADA: %s()", cmd->identificador ? cmd->identificador : "NULL");
            break;
        case CMD_RETURN:
            printf("RETURN");
            break;
        case CMD_CONSOLE_LOG:
            printf("CONSOLE.LOG");
            break;
        case CMD_VAZIO:
            printf("VAZIO");
            break;
        default:
            printf("DESCONHECIDO");
    }
    
    printf("\n");
}
