#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "tokens.h"
#include "lista_gen.h"

/* Tipos de comandos JavaScript */
typedef enum {
    CMD_DECLARACAO_VAR,      /* let x = valor; */
    CMD_ATRIBUICAO,          /* x = valor; */
    CMD_DECLARACAO_FUNCAO,   /* function nome() {...} */
    CMD_CHAMADA_FUNCAO,      /* nome(); */
    CMD_RETURN,              /* return valor; */
    CMD_IF,                  /* if (condicao) */
    CMD_ELSE,                /* else */
    CMD_WHILE,               /* while (condicao) */
    CMD_DO_WHILE,            /* do {...} while (condicao) */
    CMD_FOR,                 /* for (...) */
    CMD_CONSOLE_LOG,         /* console.log(...) */
    CMD_EXPRESSAO,           /* expressoes gerais */
    CMD_BLOCO_INICIO,        /* { */
    CMD_BLOCO_FIM,           /* } */
    CMD_VAZIO,               /* linha vazia */
    CMD_DESCONHECIDO
} TipoComando;

/* Estrutura do comando parseado */
typedef struct {
    TipoComando tipo;
    char *identificador;      /* Nome da variavel ou funcao */
    ListaGen *parametros;     /* Lista de parametros */
    ListaGen *expressao;      /* Expressao a ser avaliada */
    struct comando *corpo;    /* Corpo de funcoes/loops */
    struct comando *proximo;  /* Proximo comando */
    int linha_origem;         /* Linha do codigo fonte */
} Comando;

/* Estrutura para expressoes matematicas */
typedef struct no_expressao {
    char terminal;            /* 1=valor/operador, 0=sublista */
    union {
        struct {
            char tipo;        /* 'V'=valor, 'O'=operador, 'F'=funcao */
            char valor[100];  /* String do valor/operador/funcao */
        } atomo;
        struct {
            struct no_expressao *cabeca;
            struct no_expressao *cauda;
        } lista;
    } conteudo;
} NoExpressao;

/* Funcoes principais de parsing */
Comando* parsear_linha(NoToken *tokens, int numero_linha);
Comando* parsear_programa(ProgramaTokenizado *programa);

/* Funcoes especificas por tipo de comando */
Comando* parsear_declaracao_variavel(NoToken **tokens, int linha);
Comando* parsear_atribuicao(NoToken **tokens, int linha);
Comando* parsear_declaracao_funcao(NoToken **tokens, int linha);
Comando* parsear_chamada_funcao(NoToken **tokens, int linha);
Comando* parsear_return(NoToken **tokens, int linha);
Comando* parsear_if(NoToken **tokens, int linha);
Comando* parsear_while(NoToken **tokens, int linha);
Comando* parsear_do_while(NoToken **tokens, int linha);
Comando* parsear_for(NoToken **tokens, int linha);
Comando* parsear_console_log(NoToken **tokens, int linha);

/* Funcoes de expressoes */
ListaGen* parsear_expressao(NoToken **tokens);
ListaGen* parsear_expressao_string(char *expr_str);
NoExpressao* construir_arvore_expressao(char *expressao);

/* Funcoes auxiliares */
NoToken* avancar_token(NoToken **tokens);
char* obter_valor_token(NoToken *token);
int verificar_token_tipo(NoToken *token, TipoToken tipo);
int verificar_token_valor(NoToken *token, char *valor);

/* Funcoes de liberacao */
void liberar_comando(Comando *cmd);
void liberar_expressao(NoExpressao *expr);

/* Funcoes de debug */
void imprimir_comando(Comando *cmd);
void imprimir_arvore_expressao(NoExpressao *expr);

#endif
