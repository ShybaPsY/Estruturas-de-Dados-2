#include "listagen.h"

//Exercicio 1 - ordenar os atomos de cada sublista
//as sublistas ficam onde estao, so os atomos trocam de lugar

void ordenar(ListaGen *l){
	ListaGen *a, *b;
	char aux[8];
	
	for(a=l; !nula(a); a=tail(a)){
		if(atomo(head(a))){
			for(b=tail(a); !nula(b); b=tail(b)){
				if(atomo(head(b)) && strcmp(head(a)->no.info, head(b)->no.info) > 0){
					strcpy(aux, head(a)->no.info);
					strcpy(head(a)->no.info, head(b)->no.info);
					strcpy(head(b)->no.info, aux);
				}
			}
		}
		else
			ordenar(head(a));
	}
}

int main(){
	ListaGen *l;
	
	ListaGen_Init(&l);
	lerLista(&l);
	ordenar(l);
	printf("Ordenada: ");
	exibir(l);
	printf("\n");
	destroi(&l);
	
	return 0;
}
