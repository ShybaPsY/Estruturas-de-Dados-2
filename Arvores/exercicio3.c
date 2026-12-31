#include "arvore.h"
#include "pilha.h"

//Exercicio 3 - percursos iterativos usando pilha

//a)
void preOrdem(Arvore *raiz){
	Pilha *p;
	
	init(&p);
	push(&p, raiz);
	while(!isEmpty(p)){
		pop(&p, &raiz);
		while(raiz!=NULL){
			printf("%d ", raiz->info);
			push(&p, raiz->dir);
			raiz = raiz->esq;
		}
	}
	printf("\n");
}

//b)
void inOrdem(Arvore *raiz){
	Pilha *p;
	
	init(&p);
	while(raiz!=NULL || !isEmpty(p)){
		while(raiz!=NULL){
			push(&p, raiz);
			raiz = raiz->esq;
		}
		pop(&p, &raiz);
		printf("%d ", raiz->info);
		raiz = raiz->dir;
	}
	printf("\n");
}

//c) o no so sai da pilha depois que a direita dele ja foi exibida
void posOrdem(Arvore *raiz){
	Pilha *p;
	Arvore *ultimo, *aux;
	
	init(&p);
	ultimo = NULL;
	while(raiz!=NULL || !isEmpty(p)){
		while(raiz!=NULL){
			push(&p, raiz);
			raiz = raiz->esq;
		}
		aux = top(p);
		if(aux->dir!=NULL && aux->dir!=ultimo)
			raiz = aux->dir;
		else{
			pop(&p, &ultimo);
			printf("%d ", ultimo->info);
		}
	}
	printf("\n");
}

int main(){
	Arvore *raiz;
	
	inicializar(&raiz);
	lerArvore(&raiz);
	exibir(raiz, 0);
	
	printf("Pre-ordem: ");
	preOrdem(raiz);
	printf("In-ordem: ");
	inOrdem(raiz);
	printf("Pos-ordem: ");
	posOrdem(raiz);
	tornarVazia(&raiz);
	
	return 0;
}
