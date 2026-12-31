#include "tad.h"

int main(){
	ListaDupla ld;
	
	init(&ld);
	inserirInicio(&ld, 20);
	inserirInicio(&ld, 10);
	inserirFinal(&ld, 30);
	inserirFinal(&ld, 40);
	
	printf("Lista: ");
	exibir(ld);
	printf("Invertida: ");
	exibirInvertida(ld);
	
	if(busca(ld, 30) != NULL)
		printf("30 esta na lista\n");
	if(!exclui(&ld, 99))
		printf("99 nao esta na lista\n");
	
	exclui(&ld, 10);
	exclui(&ld, 30);
	exclui(&ld, 40);
	printf("Lista: ");
	exibir(ld);
	printf("Invertida: ");
	exibirInvertida(ld);
	
	exclui(&ld, 20);
	if(isEmpty(ld))
		printf("Lista vazia\n");
	
	return 0;
}
