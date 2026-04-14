#include "pilha.h"

/* Inicializa uma pilha vazia */
int pilha_inicializar(Pilha *pilha) {
    if (!pilha) return 0;
    
    pilha->topo = NULL;
    pilha->tamanho = 0;
    return 1;
}

/* Empilha um elemento */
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

/* Desempilha um elemento */
void* pilha_desempilhar(Pilha *pilha) {
    if (!pilha || pilha_vazia(pilha)) return NULL;
    
    NoPilha *no_topo = pilha->topo;
    void *dado = no_topo->dado;
    
    pilha->topo = no_topo->anterior;
    pilha->tamanho--;
    
    free(no_topo);
    return dado;
}

/* Acessa o elemento do topo sem remover */
void* pilha_topo(Pilha *pilha) {
    if (!pilha || pilha_vazia(pilha)) return NULL;
    return pilha->topo->dado;
}

/* Verifica se a pilha esta vazia */
int pilha_vazia(Pilha *pilha) {
    if (!pilha) return 1;
    return pilha->topo == NULL;
}

/* Retorna o tamanho da pilha */
int pilha_tamanho(Pilha *pilha) {
    if (!pilha) return 0;
    return pilha->tamanho;
}

/* Limpa todos os elementos da pilha */
void pilha_limpar(Pilha *pilha) {
    if (!pilha) return;
    
    while (!pilha_vazia(pilha)) {
        pilha_desempilhar(pilha);
    }
}

/* Destroi a pilha liberando toda memoria */
void pilha_destruir(Pilha *pilha) {
    if (!pilha) return;
    
    pilha_limpar(pilha);
    pilha->topo = NULL;
    pilha->tamanho = 0;
}
