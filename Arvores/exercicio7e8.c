#include "avl.h"

//Exercicios 7 e 8 - inserir e excluir na AVL
//monta duas arvores iguais, uma so com as recursivas e outra so com as iterativas

int main(){
	Avl *raiz1, *raiz2;
	int info;
	
	raiz1 = NULL;
	raiz2 = NULL;
	printf("Valores (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		inserirRecursivo(&raiz1, info);
		inserirIterativo(&raiz2, info);
		scanf("%d", &info);
	}
	printf("\nRecursiva:\n");
	exibir(raiz1, 0);
	printf("\nIterativa:\n");
	exibir(raiz2, 0);
	
	printf("\nValores para excluir (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		excluirRecursivo(&raiz1, info);
		excluirIterativo(&raiz2, info);
		scanf("%d", &info);
	}
	printf("\nRecursiva:\n");
	exibir(raiz1, 0);
	printf("\nIterativa:\n");
	exibir(raiz2, 0);
	
	tornarVazia(&raiz1);
	tornarVazia(&raiz2);
	return 0;
}
