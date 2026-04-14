#include <stdio.h>
#include <stdlib.h>

struct caixa{
	int info;
	struct caixa *prox;
};

typedef struct caixa Caixa;

void init(Caixa **f){
	*f = NULL;
}

void enqueue(Caixa **f, int info){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	Caixa *aux;
	
	nova->info = info;
	nova->prox=NULL;
	
	if(*f == NULL)
		*f=nova;
	else{
		aux = *f;
		while(aux->prox!=NULL){
			aux = aux->prox;
		}
		aux->prox = nova;
	}
}

void dequeue(Caixa **f, int *info){
	Caixa *aux;
	
	if(*f == NULL){
		info = -1;
	}
	else{
		aux = *f;
		*f = *f->prox;
		info = aux->info;
		free(aux);
	}
}

char isEmpty(Caixa *f){
	return f==NULL;
}

































