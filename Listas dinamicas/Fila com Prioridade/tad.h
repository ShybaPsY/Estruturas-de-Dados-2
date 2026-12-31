#include <stdio.h>
#include <stdlib.h>

struct caixa{
	int info, prioridade;
	struct caixa *prox;
};

typedef struct caixa Caixa;

void init(Caixa **f){
	*f = NULL;
}

char isEmpty(Caixa *f){
	return f==NULL;
}

//a prioridade 1 e a maior, quem chega depois fica atras dos que tem a mesma
void enqueue(Caixa **f, int info, int prioridade){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	Caixa *aux;
	
	nova->info = info;
	nova->prioridade = prioridade;
	
	if(*f==NULL || prioridade < (*f)->prioridade){
		nova->prox = *f;
		*f = nova;
	}
	else{
		aux = *f;
		while(aux->prox!=NULL && aux->prox->prioridade <= prioridade){
			aux = aux->prox;
		}
		nova->prox = aux->prox;
		aux->prox = nova;
	}
}

void dequeue(Caixa **f, int *info, int *prioridade){
	Caixa *aux;
	
	if(*f == NULL){
		*info = -1;
		*prioridade = -1;
	}
	else{
		aux = *f;
		*f = (*f)->prox;
		*info = aux->info;
		*prioridade = aux->prioridade;
		free(aux);
	}
}
