#include "listagen.h"

//Exercicio 3 - excluir os atomos de um nivel, junto com os nodos que apontam para eles

void exclui_nivel(ListaGen **l, int nivel){
	ListaGen *aux;
	
	if(!nula(*l)){
		if(nivel==1 && atomo(head(*l))){
			aux = *l;
			*l = tail(*l);
			free(head(aux));
			free(aux);
			exclui_nivel(l, nivel);
		}
		else{
			if(nivel>1 && !atomo(head(*l)))
				exclui_nivel(&(*l)->no.lista.head, nivel-1);
			exclui_nivel(&(*l)->no.lista.tail, nivel);
		}
	}
}

int main(){
	ListaGen *l;
	int nivel;
	
	ListaGen_Init(&l);
	lerLista(&l);
	printf("Nivel: ");
	scanf("%d", &nivel);
	
	exclui_nivel(&l, nivel);
	exibir(l);
	printf("\n");
	destroi(&l);
	
	return 0;
}
