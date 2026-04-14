#ifndef PILHA_H
#define PILHA_H

#include <stdio.h>
#include <stdlib.h>

/* Estrutura do no da pilha */
struct no_pilha {
    void *dado;
    struct no_pilha *anterior;
};

typedef struct no_pilha NoPilha;

/* Estrutura da pilha */
typedef struct {
    NoPilha *topo;
    int tamanho;
} Pilha;

/* Operacoes basicas da pilha */
int pilha_inicializar(Pilha *pilha);
int pilha_empilhar(Pilha *pilha, void *elemento);
void* pilha_desempilhar(Pilha *pilha);
void* pilha_topo(Pilha *pilha);
int pilha_vazia(Pilha *pilha);
int pilha_tamanho(Pilha *pilha);
void pilha_limpar(Pilha *pilha);
void pilha_destruir(Pilha *pilha);

#endif
