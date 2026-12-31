#include <stdio.h>
#include <stdlib.h>

struct caixa{
	int info;
	struct caixa *prox;
};

typedef struct caixa Caixa;

void init(Caixa **p){
	*p = NULL;
}

char isEmpty(Caixa *p){
	return p==NULL;
}

void push(Caixa **p, int info){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	
	nova->info = info;
	nova->prox = *p;
	*p = nova;
}

void pop(Caixa **p, int *info){
	Caixa *aux;
	
	if(*p == NULL)
		*info = -1;
	else{
		aux = *p;
		*p = (*p)->prox;
		*info = aux->info;
		free(aux);
	}
}

int top(Caixa *p){
	if(p == NULL)
		return -1;
	return p->info;
}
