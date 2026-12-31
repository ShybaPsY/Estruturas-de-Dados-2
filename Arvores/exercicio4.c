#include "arvore.h"

//Exercicio 4 - a funcao tornarVazia esta no arvore.h, porque os outros tambem usam

int main(){
	Arvore *raiz;
	
	inicializar(&raiz);
	lerArvore(&raiz);
	exibir(raiz, 0);
	
	tornarVazia(&raiz);
	if(raiz == NULL)
		printf("A arvore esta vazia\n");
	
	return 0;
}
