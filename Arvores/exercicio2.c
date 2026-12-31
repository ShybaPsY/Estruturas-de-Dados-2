#include "arvore.h"

//Exercicio 2 - pai de um no da ABB, NULL se ele nao existe ou se e a raiz

Arvore *buscaPai(Arvore *raiz, int info){
	Arvore *pai = NULL;
	
	while(raiz!=NULL && raiz->info!=info){
		pai = raiz;
		if(info < raiz->info)
			raiz = raiz->esq;
		else
			raiz = raiz->dir;
	}
	if(raiz == NULL)
		pai = NULL;
	return pai;
}

int main(){
	Arvore *raiz, *pai;
	int info;
	
	inicializar(&raiz);
	lerArvore(&raiz);
	exibir(raiz, 0);
	
	printf("No (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		pai = buscaPai(raiz, info);
		if(pai!=NULL)
			printf("Pai do %d: %d\n", info, pai->info);
		else{
			if(busca(raiz, info) == NULL)
				printf("%d nao esta na arvore\n", info);
			else
				printf("%d e a raiz\n", info);
		}
		printf("No (0 termina): ");
		scanf("%d", &info);
	}
	tornarVazia(&raiz);
	
	return 0;
}
