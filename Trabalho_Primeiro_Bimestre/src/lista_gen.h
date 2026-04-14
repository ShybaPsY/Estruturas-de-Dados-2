#ifndef LISTA_GEN_H
#define LISTA_GEN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estrutura de dados para lista generalizada */
struct reg_lista {
    struct no_lista_gen *cabeca;
    struct no_lista_gen *cauda;
};

union info_lista {
    char info[100];                    /* Para atomos (strings, numeros) */
    struct reg_lista lista;            /* Para sublistas */
};

struct no_lista_gen {
    char terminal;                     /* 1=atomo, 0=lista */
    union info_lista no;
};

typedef struct no_lista_gen ListaGen;

/* Operacoes basicas */
ListaGen* criar_no_terminal(char *info);
ListaGen* cons(ListaGen *cabeca, ListaGen *cauda);
ListaGen* obter_cabeca(ListaGen *lista);
ListaGen* obter_cauda(ListaGen *lista);

/* Utilitarios */
char eh_nula(ListaGen *lista);
char eh_atomo(ListaGen *lista);
ListaGen* duplicar_lista(ListaGen *lista);
void liberar_lista(ListaGen *lista);
void imprimir_lista(ListaGen *lista);

/* Operacoes especificas para o interpretador */
int obter_comprimento_lista(ListaGen *lista);
ListaGen* obter_elemento_indice(ListaGen *lista, int indice);
ListaGen* inserir_no_inicio(ListaGen *lista, ListaGen *elemento);
ListaGen* inserir_no_fim(ListaGen *lista, ListaGen *elemento);
ListaGen* remover_primeiro(ListaGen *lista);
ListaGen* remover_ultimo(ListaGen *lista);
ListaGen* ordenar_lista(ListaGen *lista);

#endif
