#ifndef TOKENS_H
#define TOKENS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lista_gen.h"

/* Tipos de tokens */
typedef enum {
    TOKEN_IDENTIFICADOR,
    TOKEN_NUMERO,
    TOKEN_STRING,
    TOKEN_OPERADOR,
    TOKEN_SEPARADOR,
    TOKEN_PALAVRA_CHAVE,
    TOKEN_FIM_LINHA,
    TOKEN_DESCONHECIDO
} TipoToken;

/* Estrutura de um token */
typedef struct {
    TipoToken tipo;
    char *valor;
    int linha;
    int coluna;
} Token;

/* Lista de tokens de uma linha */
typedef struct no_token {
    Token token;
    struct no_token *proximo;
} NoToken;

/* Estrutura da linha com seus tokens */
typedef struct linha_codigo {
    int numero_linha;
    NoToken *tokens;
    struct linha_codigo *proxima;
} LinhaCodigo;

/* Estrutura do programa tokenizado */
typedef struct {
    LinhaCodigo *primeira_linha;
    LinhaCodigo *linha_atual;
    LinhaCodigo *ultima_executada;
    int total_linhas;
    char *nome_arquivo;
} ProgramaTokenizado;

/* Funcoes principais */
int carregar_arquivo_js(ProgramaTokenizado *programa, char *nome_arquivo);
int processar_linha(ProgramaTokenizado *programa, char *linha_texto, int numero_linha);
char* ler_linha_arquivo(FILE *arquivo);
void liberar_programa(ProgramaTokenizado *programa);

/* Funcoes de tokenizacao */
NoToken* tokenizar_linha(char *linha, int numero_linha);
Token criar_token(TipoToken tipo, char *valor, int linha, int coluna);
TipoToken identificar_tipo_token(char *valor);
int eh_palavra_chave(char *palavra);
int eh_operador(char *str);
int eh_numero(char *str);

/* Utilitarios */
void imprimir_programa_tokenizado(ProgramaTokenizado *programa);
void imprimir_linha_tokens(LinhaCodigo *linha);
LinhaCodigo* obter_linha_numero(ProgramaTokenizado *programa, int numero);
int definir_linha_atual(ProgramaTokenizado *programa, int numero);

/* Funcoes de navegacao para stepping */
int avancar_linha_atual(ProgramaTokenizado *programa);
int voltar_linha_atual(ProgramaTokenizado *programa);
void marcar_linha_executada(ProgramaTokenizado *programa, int numero);

#endif
