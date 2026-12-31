#include "listagen.h"

//Exercicio 6 - descer todos os atomos para o ultimo nivel

int profundidade(ListaGen *l){
	int maior, aux;
	
	maior = 0;
	while(!nula(l)){
		if(!atomo(head(l))){
			aux = profundidade(head(l));
			if(aux > maior)
				maior = aux;
		}
		l = tail(l);
	}
	return maior+1;
}

//cada nivel que falta e um nodo a mais em cima do atomo
void descer(ListaGen *l, int nivel, int ultimo){
	int i;
	
	while(!nula(l)){
		if(atomo(head(l))){
			for(i=nivel; i<ultimo; i++){
				l->no.lista.head = cons(head(l), NULL);
			}
		}
		else
			descer(head(l), nivel+1, ultimo);
		l = tail(l);
	}
}

int main(){
	ListaGen *l;
	
	ListaGen_Init(&l);
	lerLista(&l);
	descer(l, 1, profundidade(l));
	exibir(l);
	printf("\n");
	destroi(&l);
	
	return 0;
}
