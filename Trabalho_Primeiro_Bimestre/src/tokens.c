#include "tokens.h"

/* Palavras-chave do JavaScript suportadas */
static char *palavras_chave[] = {
    "let", "function", "return", "if", "else", "while", "do", "for",
    "console", "log", "length", "push", "pop", "shift", "unshift", 
    "sort", "Math", "sqrt", "abs", NULL
};

/* Operadores suportados (ordenados por tamanho para reconhecimento correto) */
static char *operadores[] = {
    "**", "==", "!=", ">=", "<=", "&&", "||",
    "+", "-", "*", "/", "%", ">", "<", "!", "=", NULL
};

/* Le uma linha completa do arquivo usando fgetc + realloc */
char* ler_linha_arquivo(FILE *arquivo) {
    if (!arquivo) return NULL;
    
    int capacidade = 128;
    int tamanho = 0;
    char *linha = (char*)malloc(capacidade);
    if (!linha) return NULL;
    
    int c;
    while ((c = fgetc(arquivo)) != EOF && c != '\n') {
        /* Expande buffer se necessario */
        if (tamanho >= capacidade - 1) {
            capacidade *= 2;
            char *nova_linha = (char*)realloc(linha, capacidade);
            if (!nova_linha) {
                free(linha);
                return NULL;
            }
            linha = nova_linha;
        }
        
        linha[tamanho++] = (char)c;
    }
    
    linha[tamanho] = '\0';
    
    /* Se nao leu nada e chegou ao fim do arquivo */
    if (tamanho == 0 && c == EOF) {
        free(linha);
        return NULL;
    }
    
    return linha;
}

/* Carrega arquivo JavaScript completo */
int carregar_arquivo_js(ProgramaTokenizado *programa, char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir arquivo: %s\n", nome_arquivo);
        return 0;
    }
    
    /* Inicializa estrutura do programa */
    programa->primeira_linha = NULL;
    programa->linha_atual = NULL;
    programa->ultima_executada = NULL;
    programa->total_linhas = 0;
    programa->nome_arquivo = (char*)malloc(strlen(nome_arquivo) + 1);
    strcpy(programa->nome_arquivo, nome_arquivo);
    
    LinhaCodigo *ultima_linha = NULL;
    char *linha_texto;
    int numero_linha = 1;
    
    /* Le linha por linha */
    while ((linha_texto = ler_linha_arquivo(arquivo)) != NULL) {
        /* Cria nova linha */
        LinhaCodigo *nova_linha = (LinhaCodigo*)malloc(sizeof(LinhaCodigo));
        nova_linha->numero_linha = numero_linha;
        nova_linha->tokens = tokenizar_linha(linha_texto, numero_linha);
        nova_linha->proxima = NULL;
        
        /* Conecta na lista */
        if (!programa->primeira_linha) {
            programa->primeira_linha = nova_linha;
            programa->linha_atual = nova_linha;
        } else {
            ultima_linha->proxima = nova_linha;
        }
        
        ultima_linha = nova_linha;
        programa->total_linhas++;
        numero_linha++;
        
        free(linha_texto);
    }
    
    fclose(arquivo);
    return 1;
}

/* Tokeniza uma linha de codigo */
NoToken* tokenizar_linha(char *linha, int numero_linha) {
    if (!linha) return NULL;
    
    NoToken *primeiro_token = NULL;
    NoToken *ultimo_token = NULL;
    
    int i = 0;
    int len = strlen(linha);
    int coluna = 1;
    
    while (i < len) {
        /* Pula espacos em branco */
        while (i < len && isspace(linha[i])) {
            i++;
            coluna++;
        }
        
        if (i >= len) break;
        
        Token novo_token;
        novo_token.linha = numero_linha;
        novo_token.coluna = coluna;
        
        /* String com aspas duplas ou simples */
        if (linha[i] == '"' || linha[i] == '\'') {
            char aspas = linha[i];
            int inicio = i + 1;
            i++; /* Pula a aspa inicial */
            
            while (i < len && linha[i] != aspas) i++;
            
            if (i < len) i++; /* Pula a aspa final */
            
            int tam_string = i - inicio - 1;
            novo_token.valor = (char*)malloc(tam_string + 1);
            strncpy(novo_token.valor, &linha[inicio], tam_string);
            novo_token.valor[tam_string] = '\0';
            novo_token.tipo = TOKEN_STRING;
        }
        /* Numeros */
        else if (isdigit(linha[i]) || (linha[i] == '.' && i + 1 < len && isdigit(linha[i + 1]))) {
            int inicio = i;
            
            while (i < len && (isdigit(linha[i]) || linha[i] == '.')) i++;
            
            int tam_numero = i - inicio;
            novo_token.valor = (char*)malloc(tam_numero + 1);
            strncpy(novo_token.valor, &linha[inicio], tam_numero);
            novo_token.valor[tam_numero] = '\0';
            novo_token.tipo = TOKEN_NUMERO;
        }
        /* Identificadores e palavras-chave */
        else if (isalpha(linha[i]) || linha[i] == '_') {
            int inicio = i;
            
            while (i < len && (isalnum(linha[i]) || linha[i] == '_')) i++;
            
            int tam_id = i - inicio;
            novo_token.valor = (char*)malloc(tam_id + 1);
            strncpy(novo_token.valor, &linha[inicio], tam_id);
            novo_token.valor[tam_id] = '\0';
            
            if (eh_palavra_chave(novo_token.valor)) {
                novo_token.tipo = TOKEN_PALAVRA_CHAVE;
            } else {
                novo_token.tipo = TOKEN_IDENTIFICADOR;
            }
        }
        /* Operadores (verifica os de 2 caracteres primeiro) */
        else {
            int operador_encontrado = 0;
            
            /* Verifica operadores de 2 caracteres */
            if (i + 1 < len) {
                char op2[3];
                op2[0] = linha[i];
                op2[1] = linha[i + 1];
                op2[2] = '\0';
                
                if (eh_operador(op2)) {
                    novo_token.valor = (char*)malloc(3);
                    strcpy(novo_token.valor, op2);
                    novo_token.tipo = TOKEN_OPERADOR;
                    i += 2;
                    operador_encontrado = 1;
                }
            }
            
            /* Verifica operadores de 1 caracter */
            if (!operador_encontrado) {
                char op1[2];
                op1[0] = linha[i];
                op1[1] = '\0';
                
                if (eh_operador(op1) || strchr("()[]{},;", linha[i])) {
                    novo_token.valor = (char*)malloc(2);
                    strcpy(novo_token.valor, op1);
                    novo_token.tipo = strchr("()[]{},;", linha[i]) ? TOKEN_SEPARADOR : TOKEN_OPERADOR;
                    i++;
                    operador_encontrado = 1;
                }
            }
            
            /* Caractere desconhecido */
            if (!operador_encontrado) {
                novo_token.valor = (char*)malloc(2);
                novo_token.valor[0] = linha[i];
                novo_token.valor[1] = '\0';
                novo_token.tipo = TOKEN_DESCONHECIDO;
                i++;
            }
        }
        
        /* Adiciona token à lista */
        NoToken *no_token = (NoToken*)malloc(sizeof(NoToken));
        no_token->token = novo_token;
        no_token->proximo = NULL;
        
        if (!primeiro_token) {
            primeiro_token = no_token;
        } else {
            ultimo_token->proximo = no_token;
        }
        ultimo_token = no_token;
        
        coluna = i + 1;
    }
    
    return primeiro_token;
}

/* Verifica se uma palavra eh palavra-chave */
int eh_palavra_chave(char *palavra) {
    int i = 0;
    while (palavras_chave[i]) {
        if (strcmp(palavra, palavras_chave[i]) == 0) {
            return 1;
        }
        i++;
    }
    return 0;
}

/* Verifica se uma string eh um operador */
int eh_operador(char *str) {
    int i = 0;
    while (operadores[i]) {
        if (strcmp(str, operadores[i]) == 0) {
            return 1;
        }
        i++;
    }
    return 0;
}

/* Verifica se uma string representa um numero */
int eh_numero(char *str) {
    if (!str || *str == '\0') return 0;
    
    int i = 0;
    int pontos = 0;
    
    while (str[i]) {
        if (str[i] == '.') {
            pontos++;
            if (pontos > 1) return 0;
        } else if (!isdigit(str[i])) {
            return 0;
        }
        i++;
    }
    
    return 1;
}

/* Imprime programa tokenizado */
void imprimir_programa_tokenizado(ProgramaTokenizado *programa) {
    if (!programa || !programa->primeira_linha) return;
    
    printf("=== Programa Tokenizado: %s ===\n", programa->nome_arquivo);
    
    LinhaCodigo *linha_atual = programa->primeira_linha;
    while (linha_atual) {
        printf("Linha %d: ", linha_atual->numero_linha);
        imprimir_linha_tokens(linha_atual);
        printf("\n");
        linha_atual = linha_atual->proxima;
    }
}

/* Imprime tokens de uma linha */
void imprimir_linha_tokens(LinhaCodigo *linha) {
    if (!linha || !linha->tokens) return;
    
    NoToken *token_atual = linha->tokens;
    while (token_atual) {
        printf("[%s] ", token_atual->token.valor);
        token_atual = token_atual->proximo;
    }
}

/* Obtem linha por numero */
LinhaCodigo* obter_linha_numero(ProgramaTokenizado *programa, int numero) {
    if (!programa) return NULL;
    
    LinhaCodigo *linha_atual = programa->primeira_linha;
    while (linha_atual) {
        if (linha_atual->numero_linha == numero) {
            return linha_atual;
        }
        linha_atual = linha_atual->proxima;
    }
    
    return NULL;
}

/* Define linha atual para stepping */
int definir_linha_atual(ProgramaTokenizado *programa, int numero) {
    if (!programa) return 0;
    
    LinhaCodigo *linha = obter_linha_numero(programa, numero);
    if (linha) {
        programa->linha_atual = linha;
        return 1;
    }
    
    return 0;
}

/* Avanca para proxima linha */
int avancar_linha_atual(ProgramaTokenizado *programa) {
    if (!programa || !programa->linha_atual) return 0;
    
    programa->ultima_executada = programa->linha_atual;
    
    if (programa->linha_atual->proxima) {
        programa->linha_atual = programa->linha_atual->proxima;
        return 1;
    }
    
    return 0; /* Fim do programa */
}

/* Volta para linha anterior */
int voltar_linha_atual(ProgramaTokenizado *programa) {
    if (!programa || !programa->linha_atual) return 0;
    
    /* Procura linha anterior */
    LinhaCodigo *linha_anterior = programa->primeira_linha;
    
    if (linha_anterior == programa->linha_atual) return 0; /* Ja na primeira linha */
    
    while (linha_anterior && linha_anterior->proxima != programa->linha_atual) {
        linha_anterior = linha_anterior->proxima;
    }
    
    if (linha_anterior) {
        programa->linha_atual = linha_anterior;
        return 1;
    }
    
    return 0;
}

/* Marca linha como executada */
void marcar_linha_executada(ProgramaTokenizado *programa, int numero) {
    if (!programa) return;
    
    LinhaCodigo *linha = obter_linha_numero(programa, numero);
    if (linha) {
        programa->ultima_executada = linha;
    }
}

/* Libera memoria do programa */
void liberar_programa(ProgramaTokenizado *programa) {
    if (!programa) return;
    
    LinhaCodigo *linha_atual = programa->primeira_linha;
    while (linha_atual) {
        LinhaCodigo *proxima_linha = linha_atual->proxima;
        
        /* Libera tokens da linha */
        NoToken *token_atual = linha_atual->tokens;
        while (token_atual) {
            NoToken *proximo_token = token_atual->proximo;
            free(token_atual->token.valor);
            free(token_atual);
            token_atual = proximo_token;
        }
        
        free(linha_atual);
        linha_atual = proxima_linha;
    }
    
    if (programa->nome_arquivo) {
        free(programa->nome_arquivo);
    }
    
    programa->primeira_linha = NULL;
    programa->linha_atual = NULL;
    programa->ultima_executada = NULL;
    programa->total_linhas = 0;
}
