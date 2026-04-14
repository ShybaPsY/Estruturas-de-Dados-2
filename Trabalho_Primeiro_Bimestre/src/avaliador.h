#ifndef AVALIADOR_H
#define AVALIADOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "lista_gen.h"
#include "parser.h"
#include "pilha.h"

/* Tipos de valores JavaScript */
typedef enum {
    VALOR_NUMERO,
    VALOR_STRING,
    VALOR_ARRAY,
    VALOR_FUNCAO,
    VALOR_INDEFINIDO
} TipoValor;

/* Estrutura de um valor JavaScript */
typedef struct {
    TipoValor tipo;
    union {
        double numero;
        char *string;
        ListaGen *array;
        struct {
            char *nome;
            ListaGen *parametros;
            int linha_inicio;
        } funcao;
    } dados;
} Valor;

/* Estrutura de variavel no escopo */
typedef struct variavel {
    char *nome;
    Valor valor;
    struct variavel *proxima;
} Variavel;

/* Frame de execucao */
typedef struct frame {
    char *nome_funcao;
    Variavel *variaveis;
    int linha_retorno;
    struct frame *anterior;
} Frame;

/* Contexto de execucao */
typedef struct {
    Pilha pilha_frames;
    Frame *frame_atual;
    Valor valor_retorno;
    char tem_retorno;
    char *buffer_console;
    int tamanho_buffer_console;
} ContextoExecucao;

/* Funcoes principais */
int inicializar_contexto(ContextoExecucao *ctx);
int executar_comando(Comando *cmd, ContextoExecucao *ctx);
Valor avaliar_expressao(ListaGen *expr, ContextoExecucao *ctx);
void finalizar_contexto(ContextoExecucao *ctx);

/* Funcoes de execucao por tipo de comando */
int executar_declaracao_var(Comando *cmd, ContextoExecucao *ctx);
int executar_atribuicao(Comando *cmd, ContextoExecucao *ctx);
int executar_chamada_funcao(Comando *cmd, ContextoExecucao *ctx);
int executar_return(Comando *cmd, ContextoExecucao *ctx);
int executar_console_log(Comando *cmd, ContextoExecucao *ctx);

/* Funcoes de valores */
Valor criar_valor_numero(double numero);
Valor criar_valor_string(char *string);
Valor criar_valor_array(ListaGen *array);
Valor criar_valor_indefinido();
void liberar_valor(Valor *valor);
Valor copiar_valor(Valor *original);

/* Funcoes de variaveis */
int definir_variavel(ContextoExecucao *ctx, char *nome, Valor valor);
Valor* obter_variavel(ContextoExecucao *ctx, char *nome);
int existe_variavel(ContextoExecucao *ctx, char *nome);

/* Funcoes de frames */
int empilhar_frame(ContextoExecucao *ctx, char *nome_funcao, int linha_retorno);
int desempilhar_frame(ContextoExecucao *ctx);

/* Funcoes de expressoes matematicas */
Valor avaliar_expressao_aritmetica(char *expressao, ContextoExecucao *ctx);
double calcular_operacao(double a, double b, char *operador);
double aplicar_funcao_math(char *funcao, double valor);

/* Funcoes de arrays */
Valor executar_metodo_array(Valor *array, char *metodo, ListaGen *argumentos, ContextoExecucao *ctx);
int obter_tamanho_array(ListaGen *array);
Valor obter_elemento_array(ListaGen *array, int indice);
int definir_elemento_array(ListaGen *array, int indice, Valor valor);

/* Funcoes de operadores logicos */
int avaliar_condicao(ListaGen *condicao, ContextoExecucao *ctx);
int comparar_valores(Valor *a, Valor *b, char *operador);

/* Funcoes de console */
void adicionar_ao_console(ContextoExecucao *ctx, char *texto);
char* formatar_valor_para_string(Valor *valor);

/* Funcoes auxiliares */
int eh_numero_string(char *str);
double converter_para_numero(char *str);
char* converter_para_string(Valor *valor);
void imprimir_valor(Valor *valor);

#endif
