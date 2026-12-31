#include "arvore.h"

//Exercicio 1 - nivel de um no da ABB
//a raiz esta no nivel 0, devolve -1 se o no nao existe

int nivel(Arvore *raiz, int info){
	int cont = 0;
	
	while(raiz!=NULL && raiz->info!=info){
		if(info < raiz->info)
			raiz = raiz->esq;
		else
			raiz = raiz->dir;
		cont++;
	}
	if(raiz == NULL)
		cont = -1;
	return cont;
}

int main(){
	Arvore *raiz;
	int info;
	
	inicializar(&raiz);
	lerArvore(&raiz);
	exibir(raiz, 0);
	
	printf("No (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		printf("Nivel do %d: %d\n", info, nivel(raiz, info));
		printf("No (0 termina): ");
		scanf("%d", &info);
	}
	tornarVazia(&raiz);
	
	return 0;
}
