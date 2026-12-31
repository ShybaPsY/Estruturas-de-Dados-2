#include <stdio.h>
#include <stdlib.h>

struct caixa{
	int info;
	struct caixa *ant, *prox;
};

typedef struct caixa Caixa;

struct listaDupla{
	Caixa *inicio, *fim;
};

typedef struct listaDupla ListaDupla;

void init(ListaDupla *ld){
	ld->inicio = NULL;
	ld->fim = NULL;
}

char isEmpty(ListaDupla ld){
	return ld.inicio==NULL;
}

void inserirInicio(ListaDupla *ld, int info){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	
	nova->info = info;
	nova->ant = NULL;
	nova->prox = ld->inicio;
	
	if(ld->inicio == NULL)
		ld->fim = nova;
	else
		ld->inicio->ant = nova;
	ld->inicio = nova;
}

void inserirFinal(ListaDupla *ld, int info){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	
	nova->info = info;
	nova->ant = ld->fim;
	nova->prox = NULL;
	
	if(ld->fim == NULL)
		ld->inicio = nova;
	else
		ld->fim->prox = nova;
	ld->fim = nova;
}

Caixa *busca(ListaDupla ld, int info){
	Caixa *aux = ld.inicio;
	
	while(aux!=NULL && aux->info!=info){
		aux = aux->prox;
	}
	return aux;
}

//devolve 0 se o elemento nao existe
char exclui(ListaDupla *ld, int info){
	Caixa *aux = busca(*ld, info);
	
	if(aux == NULL)
		return 0;
	
	if(aux->ant == NULL)
		ld->inicio = aux->prox;
	else
		aux->ant->prox = aux->prox;
	
	if(aux->prox == NULL)
		ld->fim = aux->ant;
	else
		aux->prox->ant = aux->ant;
	
	free(aux);
	return 1;
}

void exibir(ListaDupla ld){
	Caixa *aux = ld.inicio;
	
	while(aux!=NULL){
		printf("%d ", aux->info);
		aux = aux->prox;
	}
	printf("\n");
}

void exibirInvertida(ListaDupla ld){
	Caixa *aux = ld.fim;
	
	while(aux!=NULL){
		printf("%d ", aux->info);
		aux = aux->ant;
	}
	printf("\n");
}
