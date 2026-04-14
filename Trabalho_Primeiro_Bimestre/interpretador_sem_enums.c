// interpretador.c - Interpretador JavaScript sem enums
// Estruturas de Dados II - Prof. Francisco Assis da Silva
// Implementacao usando apenas unions e flags

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <conio.h>
#include <windows.h>


// ========================= CONSTANTES (substituindo enums) =========================

/* Tipos de Token */
#define TOKEN_IDENTIFICADOR 1
#define TOKEN_NUMERO 2
#define TOKEN_STRING 3
#define TOKEN_OPERADOR 4
#define TOKEN_SEPARADOR 5
#define TOKEN_PALAVRA_CHAVE 6
#define TOKEN_FIM_LINHA 7
#define TOKEN_DESCONHECIDO 8

/* Tipos de Comando */
#define CMD_DECLARACAO_VAR 1
#define CMD_ATRIBUICAO 2
#define CMD_DECLARACAO_FUNCAO 3
#define CMD_CHAMADA_FUNCAO 4
#define CMD_RETURN 5
#define CMD_CONSOLE_LOG 6
#define CMD_EXPRESSAO 7
#define CMD_VAZIO 8
#define CMD_DESCONHECIDO 9

/* Tipos de Valor */
#define VALOR_NUMERO 1
#define VALOR_STRING 2
#define VALOR_ARRAY 3
#define VALOR_FUNCAO 4
#define VALOR_INDEFINIDO 5

/* Estados do Interpretador */
#define ESTADO_PARADO 1
#define ESTADO_EXECUTANDO 2
#define ESTADO_PAUSADO 3
#define ESTADO_FINALIZADO 4
#define ESTADO_ERRO 5

/* Modos de Exibicao */
#define MODO_FONTE 1
#define MODO_MEMORIA 2
#define MODO_CONSOLE 3

// ========================= LISTA GENERALIZADA =========================

struct reg_lista {
    struct no_lista_gen *cabeca;
    struct no_lista_gen *cauda;
};

union info_lista {
    char info[100];
    struct reg_lista lista;
};

struct no_lista_gen {
    char terminal; /* flag: 1=atomo, 0=lista */
    union info_lista no;
};

typedef struct no_lista_gen ListaGen;

// Prototipos Lista Generalizada
ListaGen* criar_no_terminal(char *info);
ListaGen* cons(ListaGen *cabeca, ListaGen *cauda);
ListaGen* head(ListaGen *lista);
ListaGen* tail(ListaGen *lista);
char nula(ListaGen *lista);
char atomo(ListaGen *lista);
void liberar_lista(ListaGen *lista);
void imprimir_lista(ListaGen *lista);
ListaGen* duplicar_lista(ListaGen *lista);
int obter_comprimento_lista(ListaGen *lista);

// ========================= PILHA =========================

struct no_pilha {
    void *dado;
    struct no_pilha *anterior;
};

typedef struct no_pilha NoPilha;

struct pilha{
    NoPilha *topo;
    int tamanho;
};

typedef struct pilha Pilha;

// Prototipos Pilha
void pilha_inicializar(Pilha *pilha);
void push(Pilha *pilha, void *elemento);
NoPilha* pilha_desempilhar(Pilha *pilha);
void* pilha_topo(Pilha *pilha);
int pilha_vazia(Pilha *pilha);
void pilha_destruir(Pilha *pilha);

// ========================= TOKENS =========================

/* Token usando union */
union dados_token {
    char valor_string[100];
    double valor_numero;
    char operador[3];
};

typedef struct {
    int tipo; /* Substituindo enum por int */
    union dados_token dados;
    char *valor_original; /* Para manter compatibilidade */
    int linha;
    int coluna;
} Token;

typedef struct no_token {
    Token token;
    struct no_token *proximo;
} NoToken;

typedef struct linha_codigo {
    int numero_linha;
    NoToken *tokens;
    struct linha_codigo *proxima;
} LinhaCodigo;

typedef struct {
    LinhaCodigo *primeira_linha;
    LinhaCodigo *linha_atual;
    LinhaCodigo *ultima_executada;
    int total_linhas;
    char *nome_arquivo;
} ProgramaTokenizado;

// Prototipos Tokens
int carregar_arquivo_js(ProgramaTokenizado *programa, char *nome_arquivo);
char* ler_linha_arquivo(FILE *arquivo);
NoToken* tokenizar_linha(char *linha, int numero_linha);
int eh_palavra_chave(char *palavra);
int eh_operador(char *str);
void liberar_programa(ProgramaTokenizado *programa);
LinhaCodigo* obter_linha_numero(ProgramaTokenizado *programa, int numero);

// ========================= PARSER =========================

/* Comando usando union */
union dados_comando {
    struct {
        char *nome_variavel;
        ListaGen *expressao_inicial;
    } declaracao_var;
    
    struct {
        char *nome_variavel;
        ListaGen *expressao_valor;
    } atribuicao;
    
    struct {
        char *nome_funcao;
        ListaGen *lista_parametros;
    } declaracao_funcao;
    
    struct {
        char *nome_funcao;
        ListaGen *lista_argumentos;
    } chamada_funcao;
    
    struct {
        ListaGen *expressao_retorno;
    } retorno;
    
    struct {
        ListaGen *lista_argumentos;
    } console_log;
    
    ListaGen *expressao_generica;
};

typedef struct comando {
    int tipo; /* Substituindo enum por int */
    union dados_comando dados;
    char *identificador; /* Para compatibilidade */
    ListaGen *parametros; /* Para compatibilidade */
    ListaGen *expressao; /* Para compatibilidade */
    struct comando *proximo;
    int linha_origem;
} Comando;

// Prototipos Parser
Comando* parsear_linha(NoToken *tokens, int numero_linha);
NoToken* avancar_token(NoToken **tokens);
int verificar_token_valor(NoToken *token, char *valor);
ListaGen* parsear_expressao(NoToken **tokens);
void liberar_comando(Comando *cmd);

// ========================= AVALIADOR =========================

/* Valor usando union */
union dados_valor {
    double numero;
    char *string;
    ListaGen *array;
    struct {
        char *nome;
        ListaGen *parametros;
        int linha_inicio;
    } funcao;
};

typedef struct {
    int tipo; /* Substituindo enum por int */
    union dados_valor dados;
} Valor;

typedef struct variavel {
    char *nome;
    Valor valor;
    struct variavel *proxima;
} Variavel;

typedef struct frame {
    char *nome_funcao;
    Variavel *variaveis;
    int linha_retorno;
    struct frame *anterior;
} Frame;

typedef struct {
    Pilha pilha_frames;
    Frame *frame_atual;
    Valor valor_retorno;
    char tem_retorno;
    char *buffer_console;
    int tamanho_buffer_console;
} ContextoExecucao;

// Prototipos Avaliador
int inicializar_contexto(ContextoExecucao *ctx);
int executar_comando(Comando *cmd, ContextoExecucao *ctx);
Valor avaliar_expressao(ListaGen *expr, ContextoExecucao *ctx);
Valor criar_valor_numero(double numero);
Valor criar_valor_string(char *string);
Valor criar_valor_indefinido();
int definir_variavel(ContextoExecucao *ctx, char *nome, Valor valor);
Valor* obter_variavel(ContextoExecucao *ctx, char *nome);
int empilhar_frame(ContextoExecucao *ctx, char *nome_funcao, int linha_retorno);
int desempilhar_frame(ContextoExecucao *ctx);
void finalizar_contexto(ContextoExecucao *ctx);
char* formatar_valor_para_string(Valor *valor);
void adicionar_ao_console(ContextoExecucao *ctx, char *texto);
int eh_numero_string(char *str);
double converter_para_numero(char *str);
void liberar_valor(Valor *valor);
Valor copiar_valor(Valor *original);

// ========================= RUNTIME =========================

typedef struct {
    ProgramaTokenizado programa;
    ContextoExecucao contexto;
    int estado; /* Substituindo enum por int */
    LinhaCodigo *linha_atual_execucao;
    int numero_linha_atual;
} RuntimeInterpretador;

// Prototipos Runtime
int inicializar_runtime(RuntimeInterpretador *runtime);
int carregar_programa_runtime(RuntimeInterpretador *runtime, char *nome_arquivo);
int executar_passo(RuntimeInterpretador *runtime);
int executar_linha_atual(RuntimeInterpretador *runtime);
int avancar_para_proxima_linha(RuntimeInterpretador *runtime);
void imprimir_pilha_frames(RuntimeInterpretador *runtime);
void finalizar_runtime(RuntimeInterpretador *runtime);

// ========================= INTERFACE =========================

typedef struct {
    RuntimeInterpretador *runtime;
    int modo_atual; /* Substituindo enum por int */
} EstadoUI;

// Prototipos Interface
int inicializar_ui(EstadoUI *ui, RuntimeInterpretador *runtime);
int executar_loop_principal(EstadoUI *ui);
void renderizar_interface(EstadoUI *ui);
void limpar_tela();
void posicionar_cursor(int x, int y);
int obter_tecla_pressionada();
char* solicitar_nome_arquivo();

// ========================= IMPLEMENTACOES =========================

// Lista Generalizada
ListaGen* criar_no_terminal(char *info) {
    ListaGen *novo = (ListaGen*)malloc(sizeof(ListaGen));
    if (!novo) return NULL;
    
    novo->terminal = 1;
    strncpy(novo->no.info, info, 99);
    novo->no.info[99] = '\0';
    return novo;
}

ListaGen* cons(ListaGen *cabeca, ListaGen *cauda) {
    ListaGen *novo = (ListaGen*)malloc(sizeof(ListaGen));
    if (!novo) return NULL;
    
    novo->terminal = 0;
    novo->no.lista.cabeca = cabeca;
    novo->no.lista.cauda = cauda;
    return novo;
}

ListaGen* head(ListaGen *lista) {
    if (nula(lista) || atomo(lista)) return NULL;
    return lista->no.lista.cabeca;
}

ListaGen* tail(ListaGen *lista) {
    if (nula(lista) || atomo(lista)) return NULL;
    return lista->no.lista.cauda;
}

char nula(ListaGen *lista) {
    return lista == NULL;
}

char atomo(ListaGen *lista) {
    return !nula(lista) && lista->terminal;
}

void liberar_lista(ListaGen *lista) {
    if (nula(lista)) return;

    if (!atomo(lista)) {
        liberar_lista(head(lista));
        liberar_lista(tail(lista));
    }

    free(lista);
}

void imprimir_lista(ListaGen *lista) {
    if (nula(lista)) {
        printf("[]");
        return;
    }
    
    if (atomo(lista)) {
        printf("%s", lista->no.info);
        return;
    }
    
    printf("[");
    ListaGen *atual = lista;
    char primeiro = 1;
    
    while (!nula(atual)) {
        if (!primeiro) printf(", ");
        imprimir_lista(head(atual));
        primeiro = 0;
        atual = tail(atual);
    }
    
    printf("]");
}

ListaGen* duplicar_lista(ListaGen *lista) {
    if (nula(lista)) return NULL;
    
    if (atomo(lista)) {
        return criar_no_terminal(lista->no.info);
    }
    
    ListaGen *cabeca_dup = duplicar_lista(head(lista));
    ListaGen *cauda_dup = duplicar_lista(tail(lista));
    
    return cons(cabeca_dup, cauda_dup);
}

int obter_comprimento_lista(ListaGen *lista) {
    if (nula(lista)) return 0;
    if (atomo(lista)) return 1;
    
    int tamanho = 0;
    ListaGen *atual = lista;
    
    while (!nula(atual)) {
        tamanho++;
        atual = tail(atual);
    }
    
    return tamanho;
}

// Pilha
void pilha_inicializar(Pilha **pilha) {
    *pilha->topo = NULL;
    *pilha->tamanho = 0;
}

int pilha_empilhar(Pilha *pilha, void *elemento) {
    if (!pilha) return 0;
    
    NoPilha *novo = (NoPilha*)malloc(sizeof(NoPilha));
    if (!novo) return 0;
    
    novo->dado = elemento;
    novo->anterior = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
    
    return 1;
}

void* pilha_desempilhar(Pilha *pilha) {
    if (!pilha || pilha_vazia(pilha)) return NULL;
    
    NoPilha *no_topo = pilha->topo;
    void *dado = no_topo->dado;
    
    pilha->topo = no_topo->anterior;
    pilha->tamanho--;
    
    free(no_topo);
    return dado;
}

void* pilha_topo(Pilha *pilha) {
    if (!pilha || pilha_vazia(pilha)) 
        return NULL;
    return pilha->topo->dado;
}

int pilha_vazia(Pilha *pilha) {
    return pilha->tamanho == 0;
}

void pilha_destruir(Pilha *pilha) {
    if (!pilha) return;
    
    while (!pilha_vazia(pilha)) {
        pilha_desempilhar(pilha);
    }
}

// Tokenizacao
static char *palavras_chave[] = {
    "let", "function", "return", "if", "else", "while", "do", "for",
    "console", "log", "length", "push", "pop", "shift", "unshift", 
    "sort", "Math", "sqrt", "abs", NULL
};

static char *operadores[] = {
    "**", "==", "!=", ">=", "<=", "&&", "||",
    "+", "-", "*", "/", "%", ">", "<", "!", "=", NULL
};

char* ler_linha_arquivo(FILE *arquivo) {
    if (!arquivo) return NULL;
    
    int capacidade = 128;
    int tamanho = 0;
    char *linha = (char*)malloc(capacidade);
    if (!linha) return NULL;
    
    int c;
    while ((c = fgetc(arquivo)) != EOF && c != '\n') {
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
    
    if (tamanho == 0 && c == EOF) {
        free(linha);
        return NULL;
    }
    
    return linha;
}

int carregar_arquivo_js(ProgramaTokenizado *programa, char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir arquivo: %s\n", nome_arquivo);
        return 0;
    }
    
    programa->primeira_linha = NULL;
    programa->linha_atual = NULL;
    programa->ultima_executada = NULL;
    programa->total_linhas = 0;
    programa->nome_arquivo = (char*)malloc(strlen(nome_arquivo) + 1);
    strcpy(programa->nome_arquivo, nome_arquivo);
    
    LinhaCodigo *ultima_linha = NULL;
    char *linha_texto;
    int numero_linha = 1;
    
    while ((linha_texto = ler_linha_arquivo(arquivo)) != NULL) {
        LinhaCodigo *nova_linha = (LinhaCodigo*)malloc(sizeof(LinhaCodigo));
        nova_linha->numero_linha = numero_linha;
        nova_linha->tokens = tokenizar_linha(linha_texto, numero_linha);
        nova_linha->proxima = NULL;
        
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

NoToken* tokenizar_linha(char *linha, int numero_linha) {
    if (!linha) return NULL;
    
    NoToken *primeiro_token = NULL;
    NoToken *ultimo_token = NULL;
    
    int i = 0;
    int len = strlen(linha);
    int coluna = 1;
    
    while (i < len) {
        while (i < len && isspace(linha[i])) {
            i++;
            coluna++;
        }
        
        if (i >= len) break;
        
        Token novo_token;
        novo_token.linha = numero_linha;
        novo_token.coluna = coluna;
        
        // String
        if (linha[i] == '"' || linha[i] == '\'') {
            char aspas = linha[i];
            int inicio = i + 1;
            i++;
            
            while (i < len && linha[i] != aspas) i++;
            
            if (i < len) i++;
            
            int tam_string = i - inicio - 1;
            novo_token.valor_original = (char*)malloc(tam_string + 1);
            strncpy(novo_token.valor_original, &linha[inicio], tam_string);
            novo_token.valor_original[tam_string] = '\0';
            novo_token.tipo = TOKEN_STRING;
            strncpy(novo_token.dados.valor_string, novo_token.valor_original, 99);
        }
        // Numero
        else if (isdigit(linha[i])) {
            int inicio = i;
            
            while (i < len && (isdigit(linha[i]) || linha[i] == '.')) i++;
            
            int tam_numero = i - inicio;
            novo_token.valor_original = (char*)malloc(tam_numero + 1);
            strncpy(novo_token.valor_original, &linha[inicio], tam_numero);
            novo_token.valor_original[tam_numero] = '\0';
            novo_token.tipo = TOKEN_NUMERO;
            novo_token.dados.valor_numero = atof(novo_token.valor_original);
        }
        // Identificador
        else if (isalpha(linha[i]) || linha[i] == '_') {
            int inicio = i;
            
            while (i < len && (isalnum(linha[i]) || linha[i] == '_')) i++;
            
            int tam_id = i - inicio;
            novo_token.valor_original = (char*)malloc(tam_id + 1);
            strncpy(novo_token.valor_original, &linha[inicio], tam_id);
            novo_token.valor_original[tam_id] = '\0';
            
            if (eh_palavra_chave(novo_token.valor_original)) {
                novo_token.tipo = TOKEN_PALAVRA_CHAVE;
            } else {
                novo_token.tipo = TOKEN_IDENTIFICADOR;
            }
            strncpy(novo_token.dados.valor_string, novo_token.valor_original, 99);
        }
        // Operadores e separadores
        else {
            int operador_encontrado = 0;
            
            // Verifica operadores de 2 caracteres
            if (i + 1 < len) {
                char op2[3];
                op2[0] = linha[i];
                op2[1] = linha[i + 1];
                op2[2] = '\0';
                
                if (eh_operador(op2)) {
                    novo_token.valor_original = (char*)malloc(3);
                    strcpy(novo_token.valor_original, op2);
                    novo_token.tipo = TOKEN_OPERADOR;
                    strcpy(novo_token.dados.operador, op2);
                    i += 2;
                    operador_encontrado = 1;
                }
            }
            
            if (!operador_encontrado) {
                char op1[2];
                op1[0] = linha[i];
                op1[1] = '\0';
                
                if (eh_operador(op1) || strchr("()[]{},;.", linha[i])) {
                    novo_token.valor_original = (char*)malloc(2);
                    strcpy(novo_token.valor_original, op1);
                    novo_token.tipo = strchr("()[]{},;.", linha[i]) ? TOKEN_SEPARADOR : TOKEN_OPERADOR;
                    strcpy(novo_token.dados.operador, op1);
                    i++;
                    operador_encontrado = 1;
                }
            }
            
            if (!operador_encontrado) {
                novo_token.valor_original = (char*)malloc(2);
                novo_token.valor_original[0] = linha[i];
                novo_token.valor_original[1] = '\0';
                novo_token.tipo = TOKEN_DESCONHECIDO;
                strcpy(novo_token.dados.operador, novo_token.valor_original);
                i++;
            }
        }
        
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

void liberar_programa(ProgramaTokenizado *programa) {
    if (!programa) return;
    
    LinhaCodigo *linha_atual = programa->primeira_linha;
    while (linha_atual) {
        LinhaCodigo *proxima_linha = linha_atual->proxima;
        
        NoToken *token_atual = linha_atual->tokens;
        while (token_atual) {
            NoToken *proximo_token = token_atual->proximo;
            free(token_atual->token.valor_original);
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

// Parser - usando union para dados do comando
Comando* parsear_linha(NoToken *tokens, int numero_linha) {
    if (!tokens) return NULL;
    
    NoToken *token_atual = tokens;
    
    if (!token_atual) {
        Comando *cmd = (Comando*)malloc(sizeof(Comando));
        cmd->tipo = CMD_VAZIO;
        cmd->linha_origem = numero_linha;
        cmd->identificador = NULL;
        cmd->parametros = NULL;
        cmd->expressao = NULL;
        cmd->proximo = NULL;
        return cmd;
    }
    
    Comando *cmd = (Comando*)malloc(sizeof(Comando));
    cmd->linha_origem = numero_linha;
    cmd->parametros = NULL;
    cmd->expressao = NULL;
    cmd->proximo = NULL;
    cmd->identificador = NULL;
    
    if (verificar_token_valor(token_atual, "let")) {
        cmd->tipo = CMD_DECLARACAO_VAR;
        avancar_token(&token_atual);
        
        if (token_atual && token_atual->token.tipo == TOKEN_IDENTIFICADOR) {
            cmd->dados.declaracao_var.nome_variavel = (char*)malloc(strlen(token_atual->token.valor_original) + 1);
            strcpy(cmd->dados.declaracao_var.nome_variavel, token_atual->token.valor_original);
            cmd->identificador = cmd->dados.declaracao_var.nome_variavel; /* Compatibilidade */
            avancar_token(&token_atual);
        }
        
        if (token_atual && verificar_token_valor(token_atual, "=")) {
            avancar_token(&token_atual);
            cmd->dados.declaracao_var.expressao_inicial = parsear_expressao(&token_atual);
            cmd->expressao = cmd->dados.declaracao_var.expressao_inicial; /* Compatibilidade */
        }
    }
    else if (verificar_token_valor(token_atual, "function")) {
        cmd->tipo = CMD_DECLARACAO_FUNCAO;
        avancar_token(&token_atual);
        
        if (token_atual && token_atual->token.tipo == TOKEN_IDENTIFICADOR) {
            cmd->dados.declaracao_funcao.nome_funcao = (char*)malloc(strlen(token_atual->token.valor_original) + 1);
            strcpy(cmd->dados.declaracao_funcao.nome_funcao, token_atual->token.valor_original);
            cmd->identificador = cmd->dados.declaracao_funcao.nome_funcao; /* Compatibilidade */
            avancar_token(&token_atual);
        }
    }
    else if (verificar_token_valor(token_atual, "return")) {
        cmd->tipo = CMD_RETURN;
        avancar_token(&token_atual);
        cmd->dados.retorno.expressao_retorno = parsear_expressao(&token_atual);
        cmd->expressao = cmd->dados.retorno.expressao_retorno; /* Compatibilidade */
    }
    else if (verificar_token_valor(token_atual, "console")) {
        cmd->tipo = CMD_CONSOLE_LOG;
        avancar_token(&token_atual);
        
        if (token_atual && verificar_token_valor(token_atual, ".")) {
            avancar_token(&token_atual);
        }
        
        if (token_atual && verificar_token_valor(token_atual, "log")) {
            avancar_token(&token_atual);
        }
        
        if (token_atual && verificar_token_valor(token_atual, "(")) {
            avancar_token(&token_atual);
            
            ListaGen *lista_args = NULL;
            
            while (token_atual && !verificar_token_valor(token_atual, ")")) {
                ListaGen *arg = parsear_expressao(&token_atual);
                if (arg) {
                    if (!lista_args) {
                        lista_args = cons(arg, NULL);
                    } else {
                        ListaGen *novo_arg = cons(arg, NULL);
                        ListaGen *ultimo = lista_args;
                        while (!nula(obter_cauda(ultimo))) {
                            ultimo = obter_cauda(ultimo);
                        }
                        ultimo->no.lista.cauda = novo_arg;
                    }
                }
                
                if (token_atual && verificar_token_valor(token_atual, ",")) {
                    avancar_token(&token_atual);
                }
            }
            
            cmd->dados.console_log.lista_argumentos = lista_args;
            cmd->parametros = lista_args; /* Compatibilidade */
        }
    }
    else if (token_atual && token_atual->token.tipo == TOKEN_IDENTIFICADOR) {
        NoToken *segundo_token = token_atual->proximo;
        
        if (segundo_token && verificar_token_valor(segundo_token, "=")) {
            cmd->tipo = CMD_ATRIBUICAO;
            cmd->dados.atribuicao.nome_variavel = (char*)malloc(strlen(token_atual->token.valor_original) + 1);
            strcpy(cmd->dados.atribuicao.nome_variavel, token_atual->token.valor_original);
            cmd->identificador = cmd->dados.atribuicao.nome_variavel; /* Compatibilidade */
            avancar_token(&token_atual);
            avancar_token(&token_atual);
            cmd->dados.atribuicao.expressao_valor = parsear_expressao(&token_atual);
            cmd->expressao = cmd->dados.atribuicao.expressao_valor; /* Compatibilidade */
        }
        else if (segundo_token && verificar_token_valor(segundo_token, "(")) {
            cmd->tipo = CMD_CHAMADA_FUNCAO;
            cmd->dados.chamada_funcao.nome_funcao = (char*)malloc(strlen(token_atual->token.valor_original) + 1);
            strcpy(cmd->dados.chamada_funcao.nome_funcao, token_atual->token.valor_original);
            cmd->identificador = cmd->dados.chamada_funcao.nome_funcao; /* Compatibilidade */
            avancar_token(&token_atual);
            avancar_token(&token_atual);
            
            ListaGen *lista_args = NULL;
            
            while (token_atual && !verificar_token_valor(token_atual, ")")) {
                ListaGen *arg = parsear_expressao(&token_atual);
                if (arg) {
                    if (!lista_args) {
                        lista_args = cons(arg, NULL);
                    }
                }
                
                if (token_atual && verificar_token_valor(token_atual, ",")) {
                    avancar_token(&token_atual);
                }
            }
            
            cmd->dados.chamada_funcao.lista_argumentos = lista_args;
            cmd->parametros = lista_args; /* Compatibilidade */
        } else {
            cmd->tipo = CMD_EXPRESSAO;
            cmd->dados.expressao_generica = parsear_expressao(&tokens);
            cmd->expressao = cmd->dados.expressao_generica; /* Compatibilidade */
        }
    }
    else {
        cmd->tipo = CMD_EXPRESSAO;
        cmd->dados.expressao_generica = parsear_expressao(&tokens);
        cmd->expressao = cmd->dados.expressao_generica; /* Compatibilidade */
    }
    
    return cmd;
}

NoToken* avancar_token(NoToken **tokens) {
    if (*tokens) {
        NoToken *atual = *tokens;
        *tokens = (*tokens)->proximo;
        return atual;
    }
    return NULL;
}

int verificar_token_valor(NoToken *token, char *valor) {
    return token && token->token.valor_original && strcmp(token->token.valor_original, valor) == 0;
}

ListaGen* parsear_expressao(NoToken **tokens) {
    if (!*tokens) return NULL;
    
    char expressao_str[1000] = "";
    
    while (*tokens && !verificar_token_valor(*tokens, ";") && 
           !verificar_token_valor(*tokens, ")") && !verificar_token_valor(*tokens, ",")) {
        
        if (strlen(expressao_str) > 0) strcat(expressao_str, " ");
        strcat(expressao_str, (*tokens)->token.valor_original);
        avancar_token(tokens);
    }
    
    return criar_no_terminal(expressao_str);
}

void liberar_comando(Comando *cmd) {
    if (!cmd) return;
    
    /* Libera dados especificos por tipo */
    switch (cmd->tipo) {
        case CMD_DECLARACAO_VAR:
            if (cmd->dados.declaracao_var.nome_variavel) 
                free(cmd->dados.declaracao_var.nome_variavel);
            if (cmd->dados.declaracao_var.expressao_inicial) 
                liberar_lista(cmd->dados.declaracao_var.expressao_inicial);
            break;
        case CMD_ATRIBUICAO:
            if (cmd->dados.atribuicao.nome_variavel) 
                free(cmd->dados.atribuicao.nome_variavel);
            if (cmd->dados.atribuicao.expressao_valor) 
                liberar_lista(cmd->dados.atribuicao.expressao_valor);
            break;
        case CMD_DECLARACAO_FUNCAO:
            if (cmd->dados.declaracao_funcao.nome_funcao) 
                free(cmd->dados.declaracao_funcao.nome_funcao);
            if (cmd->dados.declaracao_funcao.lista_parametros) 
                liberar_lista(cmd->dados.declaracao_funcao.lista_parametros);
            break;
        case CMD_CHAMADA_FUNCAO:
            if (cmd->dados.chamada_funcao.nome_funcao) 
                free(cmd->dados.chamada_funcao.nome_funcao);
            if (cmd->dados.chamada_funcao.lista_argumentos) 
                liberar_lista(cmd->dados.chamada_funcao.lista_argumentos);
            break;
        case CMD_RETURN:
            if (cmd->dados.retorno.expressao_retorno) 
                liberar_lista(cmd->dados.retorno.expressao_retorno);
            break;
        case CMD_CONSOLE_LOG:
            if (cmd->dados.console_log.lista_argumentos) 
                liberar_lista(cmd->dados.console_log.lista_argumentos);
            break;
        case CMD_EXPRESSAO:
            if (cmd->dados.expressao_generica) 
                liberar_lista(cmd->dados.expressao_generica);
            break;
    }
    
    if (cmd->proximo) liberar_comando(cmd->proximo);
    
    free(cmd);
}

// Avaliador - usando union para valores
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

Valor criar_valor_indefinido() {
    Valor val;
    val.tipo = VALOR_INDEFINIDO;
    return val;
}

void liberar_valor(Valor *valor) {
    if (!valor) return;
    
    switch (valor->tipo) {
        case VALOR_STRING:
            if (valor->dados.string) free(valor->dados.string);
            break;
        case VALOR_ARRAY:
            if (valor->dados.array) liberar_lista(valor->dados.array);
            break;
        case VALOR_FUNCAO:
            if (valor->dados.funcao.nome) free(valor->dados.funcao.nome);
            if (valor->dados.funcao.parametros) liberar_lista(valor->dados.funcao.parametros);
            break;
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

int inicializar_contexto(ContextoExecucao *ctx) {
    if (!ctx) return 0;
    
    pilha_inicializar(&ctx->pilha_frames);
    ctx->frame_atual = NULL;
    ctx->valor_retorno = criar_valor_indefinido();
    ctx->tem_retorno = 0;
    ctx->buffer_console = NULL;
    ctx->tamanho_buffer_console = 0;
    
    return empilhar_frame(ctx, "global", 0);
}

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

int definir_variavel(ContextoExecucao *ctx, char *nome, Valor valor) {
    if (!ctx || !nome || !ctx->frame_atual) return 0;
    
    Variavel *var = ctx->frame_atual->variaveis;
    while (var) {
        if (strcmp(var->nome, nome) == 0) {
            liberar_valor(&var->valor);
            var->valor = copiar_valor(&valor);
            return 1;
        }
        var = var->proxima;
    }
    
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

int eh_numero_string(char *str) {
    if (!str || *str == '\0') return 0;
    
    int i = 0;
    int pontos = 0;
    
    if (str[0] == '-') i = 1;
    
    while (str[i]) {
        if (str[i] == '.') {
            pontos++;
            if (pontos > 1) return 0;
        } else if (!isdigit(str[i])) {
            return 0;
        }
        i++;
    }
    
    return i > (str[0] == '-' ? 1 : 0);
}

double converter_para_numero(char *str) {
    return str ? atof(str) : 0.0;
}

Valor avaliar_expressao(ListaGen *expr, ContextoExecucao *ctx) {
    if (!expr || !ctx) return criar_valor_indefinido();
    
    if (atomo(expr)) {
        char *str_expr = expr->no.info;
        
        if (eh_numero_string(str_expr)) {
            return criar_valor_numero(converter_para_numero(str_expr));
        }
        
        if ((str_expr[0] == '"' || str_expr[0] == '\'') && 
            str_expr[strlen(str_expr)-1] == str_expr[0]) {
            
            int len = strlen(str_expr);
            char *str_sem_aspas = (char*)malloc(len - 1);
            strncpy(str_sem_aspas, str_expr + 1, len - 2);
            str_sem_aspas[len - 2] = '\0';
            
            Valor val = criar_valor_string(str_sem_aspas);
            free(str_sem_aspas);
            return val;
        }
        
        Valor *var = obter_variavel(ctx, str_expr);
        if (var) {
            return copiar_valor(var);
        }
        
        /* Expressao aritmetica simples */
        if (strstr(str_expr, "+")) {
            char *pos = strstr(str_expr, "+");
            *pos = '\0';
            
            double a = converter_para_numero(str_expr);
            double b = converter_para_numero(pos + 1);
            
            *pos = '+'; /* Restaura */
            return criar_valor_numero(a + b);
        }
    }
    
    return criar_valor_indefinido();
}

int executar_comando(Comando *cmd, ContextoExecucao *ctx) {
    if (!cmd || !ctx) return 0;
    
    switch (cmd->tipo) {
        case CMD_DECLARACAO_VAR: {
            Valor valor;
            if (cmd->dados.declaracao_var.expressao_inicial) {
                valor = avaliar_expressao(cmd->dados.declaracao_var.expressao_inicial, ctx);
            } else {
                valor = criar_valor_indefinido();
            }
            return definir_variavel(ctx, cmd->dados.declaracao_var.nome_variavel, valor);
        }
        
        case CMD_ATRIBUICAO: {
            Valor valor = avaliar_expressao(cmd->dados.atribuicao.expressao_valor, ctx);
            return definir_variavel(ctx, cmd->dados.atribuicao.nome_variavel, valor);
        }
        
        case CMD_CONSOLE_LOG: {
            char buffer_linha[1000] = "";
            int primeira_arg = 1;
            
            if (cmd->dados.console_log.lista_argumentos) {
                ListaGen *args = cmd->dados.console_log.lista_argumentos;
                
                while (!nula(args)) {
                    if (!primeira_arg) strcat(buffer_linha, " ");
                    
                    ListaGen *arg = head(args);
                    Valor valor = avaliar_expressao(arg, ctx);
                    char *str_valor = formatar_valor_para_string(&valor);
                    
                    if (str_valor) {
                        strcat(buffer_linha, str_valor);
                        free(str_valor);
                    }
                    
                    primeira_arg = 0;
                    args = tail(args);
                }
            }
            
            strcat(buffer_linha, "\n");
            adicionar_ao_console(ctx, buffer_linha);
            return 1;
        }
        
        default:
            return 1;
    }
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
    
    while (!pilha_vazia(&ctx->pilha_frames)) {
        desempilhar_frame(ctx);
    }
    
    if (ctx->buffer_console) {
        free(ctx->buffer_console);
        ctx->buffer_console = NULL;
    }
    
    liberar_valor(&ctx->valor_retorno);
}

// Runtime
int inicializar_runtime(RuntimeInterpretador *runtime) {
    if (!runtime) return 0;
    
    runtime->programa.primeira_linha = NULL;
    runtime->programa.linha_atual = NULL;
    runtime->programa.ultima_executada = NULL;
    runtime->programa.total_linhas = 0;
    runtime->programa.nome_arquivo = NULL;
    
    if (!inicializar_contexto(&runtime->contexto)) return 0;
    
    runtime->estado = ESTADO_PARADO;
    runtime->linha_atual_execucao = NULL;
    runtime->numero_linha_atual = 1;
    
    return 1;
}

int carregar_programa_runtime(RuntimeInterpretador *runtime, char *nome_arquivo) {
    if (!runtime || !nome_arquivo) return 0;
    
    if (!carregar_arquivo_js(&runtime->programa, nome_arquivo)) {
        return 0;
    }
    
    runtime->linha_atual_execucao = runtime->programa.primeira_linha;
    runtime->numero_linha_atual = 1;
    runtime->estado = ESTADO_PAUSADO;
    
    return 1;
}

int executar_passo(RuntimeInterpretador *runtime) {
    if (!runtime || runtime->estado == ESTADO_FINALIZADO) return 0;
    
    if (!runtime->linha_atual_execucao) {
        runtime->estado = ESTADO_FINALIZADO;
        return 0;
    }
    
    int resultado = executar_linha_atual(runtime);
    
    if (resultado) {
        if (!avancar_para_proxima_linha(runtime)) {
            runtime->estado = ESTADO_FINALIZADO;
        }
    }
    
    return resultado;
}

int executar_linha_atual(RuntimeInterpretador *runtime) {
    if (!runtime || !runtime->linha_atual_execucao) return 0;
    
    runtime->programa.ultima_executada = runtime->linha_atual_execucao;
    
    Comando *cmd = parsear_linha(runtime->linha_atual_execucao->tokens, 
                                 runtime->linha_atual_execucao->numero_linha);
    
    int resultado = 1;
    
    if (cmd) {
        resultado = executar_comando(cmd, &runtime->contexto);
        liberar_comando(cmd);
    }
    
    return resultado;
}

int avancar_para_proxima_linha(RuntimeInterpretador *runtime) {
    if (!runtime || !runtime->linha_atual_execucao) return 0;
    
    runtime->linha_atual_execucao = runtime->linha_atual_execucao->proxima;
    
    if (runtime->linha_atual_execucao) {
        runtime->numero_linha_atual = runtime->linha_atual_execucao->numero_linha;
        return 1;
    }
    
    return 0;
}

void imprimir_pilha_frames(RuntimeInterpretador *runtime) {
    if (!runtime) return;
    
    printf("\n=== Pilha de Frames ===\n");
    printf("%-5s %-15s %-20s %-10s\n", "&", "Identificador", "Valor", "Ponteiro");
    printf("%-5s %-15s %-20s %-10s\n", "---", "-------------", "-----", "--------");
    
    Frame *frame = runtime->contexto.frame_atual;
    int endereco = 100;
    
    while (frame) {
        if (frame->linha_retorno > 0) {
            printf("%-5d %-15s %-20s [%d]\n", endereco, "[retorno]", "-", frame->linha_retorno);
            endereco += 4;
        }
        
        Variavel *var = frame->variaveis;
        while (var) {
            char *valor_str = formatar_valor_para_string(&var->valor);
            char valor_truncado[21];
            
            if (valor_str) {
                strncpy(valor_truncado, valor_str, 20);
                valor_truncado[20] = '\0';
                free(valor_str);
            } else {
                strcpy(valor_truncado, "NULL");
            }
            
            printf("%-5d %-15s %-20s NULL\n", endereco, var->nome, valor_truncado);
            endereco += 4;
            
            var = var->proxima;
        }
        
        frame = frame->anterior;
        
        if (frame) {
            printf("%-5s %-15s %-20s %-10s\n", "---", "-- Frame --", "-- Anterior --", "---");
        }
    }
}

void finalizar_runtime(RuntimeInterpretador *runtime) {
    if (!runtime) return;
    
    liberar_programa(&runtime->programa);
    finalizar_contexto(&runtime->contexto);
    runtime->estado = ESTADO_PARADO;
}

// Interface
void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void posicionar_cursor(int x, int y) {
#ifdef _WIN32
    COORD coord;
    coord.X = x - 1;
    coord.Y = y - 1;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
#else
    printf("\033[%d;%dH", y, x);
#endif
}

int obter_tecla_pressionada() {
#ifdef _WIN32
    return _getch();
#else
    return getchar();
#endif
}

char* solicitar_nome_arquivo() {
    char *nome = (char*)malloc(256);
    
    limpar_tela();
    printf("Digite o nome do arquivo JavaScript (.js): ");
    
    if (fgets(nome, 256, stdin)) {
        int len = strlen(nome);
        if (len > 0 && nome[len-1] == '\n') {
            nome[len-1] = '\0';
        }
        
        return nome;
    }
    
    free(nome);
    return NULL;
}

int inicializar_ui(EstadoUI *ui, RuntimeInterpretador *runtime) {
    if (!ui || !runtime) return 0;
    
    ui->runtime = runtime;
    ui->modo_atual = MODO_FONTE;
    
    return 1;
}

void renderizar_interface(EstadoUI *ui) {
    if (!ui) return;
    
    limpar_tela();
    
    switch (ui->modo_atual) {
        case MODO_FONTE: {
            printf("=== %s ===\n", ui->runtime->programa.nome_arquivo ? ui->runtime->programa.nome_arquivo : "Codigo Fonte");
            
            LinhaCodigo *linha = ui->runtime->programa.primeira_linha;
            int linha_num = 1;
            
            while (linha && linha_num <= 20) {
                char prefixo[10] = "    ";
                
                if (linha == ui->runtime->linha_atual_execucao) {
                    strcpy(prefixo, ">>> ");
                } else if (linha == ui->runtime->programa.ultima_executada) {
                    strcpy(prefixo, "___ ");
                }
                
                printf("%s", prefixo);
                
                NoToken *token = linha->tokens;
                while (token) {
                    printf("%s ", token->token.valor_original);
                    token = token->proximo;
                }
                printf("\n");
                
                linha = linha->proxima;
                linha_num++;
            }
            
            printf("\nEstado: ");
            switch (ui->runtime->estado) {
                case ESTADO_PARADO: printf("PARADO"); break;
                case ESTADO_EXECUTANDO: printf("EXECUTANDO"); break;
                case ESTADO_PAUSADO: printf("PAUSADO"); break;
                case ESTADO_FINALIZADO: printf("FINALIZADO"); break;
                case ESTADO_ERRO: printf("ERRO"); break;
            }
            printf(" | Linha: %d/%d\n", ui->runtime->numero_linha_atual, ui->runtime->programa.total_linhas);
            break;
        }
        
        case MODO_MEMORIA:
            imprimir_pilha_frames(ui->runtime);
            break;
            
        case MODO_CONSOLE:
            printf("=== Console ===\n");
            if (ui->runtime->contexto.buffer_console) {
                printf("%s", ui->runtime->contexto.buffer_console);
            } else {
                printf("Console vazio\n");
            }
            break;
    }
    
    printf("\n");
    printf("F7-Abrir  F8-Executar  F9-Memoria RAM  F10-Tela  ESC-Sair\n");
    printf("Ou use: 7-Abrir  8-Executar  9-Memoria  0-Tela  Q-Sair\n");
}

int executar_loop_principal(EstadoUI *ui) {
    if (!ui) return 0;
    
    int tecla;
    int continuar = 1;
    
    while (continuar) {
        renderizar_interface(ui);
        
        printf("\nPressione uma tecla: ");
        tecla = obter_tecla_pressionada();
        printf("\n");
        
        switch (tecla) {
            case '7':
            case 'f':
            case 'F': {
                char *nome_arquivo = solicitar_nome_arquivo();
                
                if (nome_arquivo) {
                    finalizar_runtime(ui->runtime);
                    inicializar_runtime(ui->runtime);
                    
                    if (carregar_programa_runtime(ui->runtime, nome_arquivo)) {
                        ui->modo_atual = MODO_FONTE;
                        printf("Arquivo carregado com sucesso: %s\n", nome_arquivo);
                    } else {
                        printf("Erro ao carregar arquivo: %s\n", nome_arquivo);
                    }
                    
                    free(nome_arquivo);
                }
                
                printf("Pressione qualquer tecla para continuar...");
                obter_tecla_pressionada();
                break;
            }
            
            case '8':
            case 13: /* Enter */
            case ' ': {
                if (ui->runtime->estado == ESTADO_FINALIZADO) {
                    printf("Programa ja foi finalizado.\n");
                } else if (!ui->runtime->programa.primeira_linha) {
                    printf("Nenhum programa carregado. Use 7 para abrir um arquivo.\n");
                } else {
                    if (executar_passo(ui->runtime)) {
                        ui->modo_atual = MODO_FONTE;
                        printf("Passo executado com sucesso.\n");
                    } else {
                        printf("Programa finalizado.\n");
                    }
                }
                
                printf("Pressione qualquer tecla para continuar...");
                obter_tecla_pressionada();
                break;
            }
            
            case '9':
                ui->modo_atual = MODO_MEMORIA;
                break;
                
            case '0':
                ui->modo_atual = MODO_CONSOLE;
                break;
                
            case 27: /* ESC */
            case 'q':
            case 'Q':
                continuar = 0;
                break;
                
            default:
                printf("Tecla nao reconhecida. Use 7,8,9,0 ou Q para sair.\n");
                printf("Pressione qualquer tecla para continuar...");
                obter_tecla_pressionada();
                break;
        }
    }
    
    return 1;
}

/* MAIN */
int main(int argc, char *argv[]) {
    printf("=== Interpretador JavaScript (sem enums) ===\n");
    printf("Estruturas de Dados II - Prof. Francisco Assis\n\n");
    
    RuntimeInterpretador runtime;
    if (!inicializar_runtime(&runtime)) {
        printf("Erro: Nao foi possivel inicializar o runtime\n");
        return 1;
    }
    
    if (argc > 1) {
        printf("Carregando arquivo: %s\n", argv[1]);
        
        if (!carregar_programa_runtime(&runtime, argv[1])) {
            printf("Erro: Nao foi possivel carregar o arquivo %s\n", argv[1]);
            finalizar_runtime(&runtime);
            return 1;
        }
        
        printf("Arquivo carregado com sucesso!\n");
    }
    
    EstadoUI ui;
    if (!inicializar_ui(&ui, &runtime)) {
        printf("Erro: Nao foi possivel inicializar a interface\n");
        finalizar_runtime(&runtime);
        return 1;
    }
    
    printf("=== Interface Iniciada (usando unions + flags) ===\n");
    printf("Use os numeros para navegar:\n");
    printf("7 - Abrir arquivo JavaScript\n");
    printf("8 - Executar passo (ou ENTER)\n");
    printf("9 - Visualizar memoria RAM\n");
    printf("0 - Visualizar console de saida\n");
    printf("Q - Sair do programa\n\n");
    
    if (argc <= 1) {
        printf("Nenhum arquivo carregado. Use 7 para abrir um arquivo .js\n");
    }
    
    printf("Pressione qualquer tecla para iniciar...");
    obter_tecla_pressionada();
    
    int resultado = executar_loop_principal(&ui);
    
    finalizar_runtime(&runtime);
    
    printf("\nInterpretador finalizado.\n");
    return resultado ? 0 : 1;
}
