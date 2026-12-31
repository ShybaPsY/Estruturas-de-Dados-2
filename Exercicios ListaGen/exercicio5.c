#include "listagen.h"

//Exercicio 5 - transformar em uma fila, a prioridade e o nivel do atomo

struct caixa{
	char info[8];
	int prioridade;
	struct caixa *prox;
};

typedef struct caixa Caixa;

void init(Caixa **f){
	*f = NULL;
}

char isEmpty(Caixa *f){
	return f==NULL;
}

void enqueue(Caixa **f, char info[], int prioridade){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	Caixa *aux;
	
	strcpy(nova->info, info);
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

void dequeue(Caixa **f, char info[], int *prioridade){
	Caixa *aux;
	
	if(*f != NULL){
		aux = *f;
		*f = (*f)->prox;
		strcpy(info, aux->info);
		*prioridade = aux->prioridade;
		free(aux);
	}
}

void transformar(ListaGen *l, Caixa **f, int nivel){
	while(!nula(l)){
		if(atomo(head(l)))
			enqueue(f, head(l)->no.info, nivel);
		else
			transformar(head(l), f, nivel+1);
		l = tail(l);
	}
}

int main(){
	ListaGen *l;
	Caixa *f;
	char info[8];
	int prioridade;
	
	ListaGen_Init(&l);
	init(&f);
	lerLista(&l);
	transformar(l, &f, 1);
	destroi(&l);
	
	printf("Fila: ");
	while(!isEmpty(f)){
		dequeue(&f, info, &prioridade);
		printf("(%s,%d) ", info, prioridade);
	}
	printf("\n");
	
	return 0;
}
