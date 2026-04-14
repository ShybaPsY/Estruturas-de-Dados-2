#include "lista_gen.h"

/* Cria um no terminal (atomo) */
ListaGen* criar_no_terminal(char *info) {
    ListaGen *novo = (ListaGen*)malloc(sizeof(ListaGen));
    if (!novo) return NULL;
    
    novo->terminal = 1;
    strncpy(novo->no.info, info, 99);
    novo->no.info[99] = '\0';
    return novo;
}

/* Operacao Cons - constroi lista com cabeca H e cauda T */
ListaGen* cons(ListaGen *cabeca, ListaGen *cauda) {
    if (cabeca && eh_atomo(cauda)) {
        printf("Cons: Segundo argumento nao pode ser atomo!\n");
        return NULL;
    }
    
    ListaGen *novo = (ListaGen*)malloc(sizeof(ListaGen));
    if (!novo) return NULL;
    
    novo->terminal = 0;
    novo->no.lista.cabeca = cabeca;
    novo->no.lista.cauda = cauda;
    return novo;
}

/* Obtem a cabeca da lista */
ListaGen* obter_cabeca(ListaGen *lista) {
    if (eh_nula(lista) || eh_atomo(lista)) {
        printf("Head: argumento deve ser lista nao vazia!\n");
        return NULL;
    }
    return lista->no.lista.cabeca;
}

/* Obtem a cauda da lista */
ListaGen* obter_cauda(ListaGen *lista) {
    if (eh_nula(lista) || eh_atomo(lista)) {
        printf("Tail: argumento deve ser lista nao vazia!\n");
        return NULL;
    }
    return lista->no.lista.cauda;
}

/* Verifica se a lista eh nula */
char eh_nula(ListaGen *lista) {
    return lista == NULL;
}

/* Verifica se eh um atomo */
char eh_atomo(ListaGen *lista) {
    return !eh_nula(lista) && lista->terminal;
}

/* Obtem o comprimento da lista */
int obter_comprimento_lista(ListaGen *lista) {
    if (eh_nula(lista)) return 0;
    if (eh_atomo(lista)) return 1;
    
    int tamanho = 0;
    ListaGen *atual = lista;
    
    while (!eh_nula(atual)) {
        tamanho++;
        atual = obter_cauda(atual);
    }
    
    return tamanho;
}

/* Obtem elemento no indice especificado */
ListaGen* obter_elemento_indice(ListaGen *lista, int indice) {
    if (eh_nula(lista) || indice < 0) return NULL;
    
    ListaGen *atual = lista;
    int i = 0;
    
    while (!eh_nula(atual) && i < indice) {
        atual = obter_cauda(atual);
        i++;
    }
    
    return eh_nula(atual) ? NULL : obter_cabeca(atual);
}

/* Insere elemento no inicio da lista */
ListaGen* inserir_no_inicio(ListaGen *lista, ListaGen *elemento) {
    return cons(elemento, lista);
}

/* Insere elemento no fim da lista */
ListaGen* inserir_no_fim(ListaGen *lista, ListaGen *elemento) {
    if (eh_nula(lista)) {
        return cons(elemento, NULL);
    }
    
    ListaGen *cabeca = obter_cabeca(lista);
    ListaGen *cauda = obter_cauda(lista);
    ListaGen *nova_cauda = inserir_no_fim(cauda, elemento);
    
    return cons(cabeca, nova_cauda);
}

/* Remove primeiro elemento */
ListaGen* remover_primeiro(ListaGen *lista) {
    if (eh_nula(lista)) return NULL;
    return obter_cauda(lista);
}

/* Remove ultimo elemento */
ListaGen* remover_ultimo(ListaGen *lista) {
    if (eh_nula(lista)) return NULL;
    
    ListaGen *cauda = obter_cauda(lista);
    if (eh_nula(cauda)) return NULL;
    
    ListaGen *cabeca = obter_cabeca(lista);
    ListaGen *nova_cauda = remover_ultimo(cauda);
    
    return cons(cabeca, nova_cauda);
}

/* Duplica uma lista */
ListaGen* duplicar_lista(ListaGen *lista) {
    if (eh_nula(lista)) return NULL;
    
    if (eh_atomo(lista)) {
        return criar_no_terminal(lista->no.info);
    }
    
    ListaGen *cabeca_dup = duplicar_lista(obter_cabeca(lista));
    ListaGen *cauda_dup = duplicar_lista(obter_cauda(lista));
    
    return cons(cabeca_dup, cauda_dup);
}

/* Libera memoria de uma lista */
void liberar_lista(ListaGen *lista) {
    if (eh_nula(lista)) return;
    
    if (!eh_atomo(lista)) {
        liberar_lista(obter_cabeca(lista));
        liberar_lista(obter_cauda(lista));
    }
    
    free(lista);
}

/* Imprime uma lista */
void imprimir_lista(ListaGen *lista) {
    if (eh_nula(lista)) {
        printf("[]");
        return;
    }
    
    if (eh_atomo(lista)) {
        printf("%s", lista->no.info);
        return;
    }
    
    printf("[");
    ListaGen *atual = lista;
    char primeiro = 1;
    
    while (!eh_nula(atual)) {
        if (!primeiro) printf(", ");
        imprimir_lista(obter_cabeca(atual));
        primeiro = 0;
        atual = obter_cauda(atual);
    }
    
    printf("]");
}

/* Funcao auxiliar para insercao ordenada */
static ListaGen* inserir_ordenado(ListaGen *lista, ListaGen *elemento) {
    if (eh_nula(lista)) {
        return cons(elemento, NULL);
    }
    
    ListaGen *cabeca = obter_cabeca(lista);
    
    /* Compara elementos (assumindo strings por simplicidade) */
    if (eh_atomo(elemento) && eh_atomo(cabeca)) {
        if (strcmp(elemento->no.info, cabeca->no.info) <= 0) {
            return cons(elemento, lista);
        }
    }
    
    ListaGen *cauda = obter_cauda(lista);
    ListaGen *nova_cauda = inserir_ordenado(cauda, elemento);
    return cons(cabeca, nova_cauda);
}

/* Ordenacao simples para arrays */
ListaGen* ordenar_lista(ListaGen *lista) {
    if (eh_nula(lista)) return NULL;
    
    /* Para simplicidade, cria uma nova lista ordenada */
    /* Implementacao basica com insertion sort */
    ListaGen *resultado = NULL;
    ListaGen *atual = lista;
    
    while (!eh_nula(atual)) {
        ListaGen *elemento = obter_cabeca(atual);
        ListaGen *elemento_copia = duplicar_lista(elemento);
        
        /* Insere elemento na posicao correta */
        resultado = inserir_ordenado(resultado, elemento_copia);
        atual = obter_cauda(atual);
    }
    
    return resultado;
}
