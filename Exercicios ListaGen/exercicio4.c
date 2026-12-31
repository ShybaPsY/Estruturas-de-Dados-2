#include "listagen.h"

//Exercicio 4 - excluir os nodos que apontam para lista nula
//limpa a sublista antes de testar, porque ela pode ficar vazia no caminho

void exclui_nulas(ListaGen **l){
	ListaGen *aux;
	
	if(!nula(*l)){
		if(!atomo(head(*l)))
			exclui_nulas(&(*l)->no.lista.head);
		
		if(nula(head(*l))){
			aux = *l;
			*l = tail(*l);
			free(aux);
			exclui_nulas(l);
		}
		else
			exclui_nulas(&(*l)->no.lista.tail);
	}
}

int main(){
	ListaGen *l;
	
	ListaGen_Init(&l);
	lerLista(&l);
	exclui_nulas(&l);
	exibir(l);
	printf("\n");
	destroi(&l);
	
	return 0;
}
