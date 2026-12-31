#include "listagen.h"

//Exercicio 2 - inserir um atomo em ordem em todas as sublistas de um nivel

void insereOrdenado(ListaGen **l, char info[]){
	ListaGen *aux, *ant;
	char achou, existe;
	int cmp;
	
	aux = *l;
	ant = NULL; //ultimo atomo menor que o novo
	achou = existe = 0;
	while(!nula(aux) && !achou){
		if(atomo(head(aux))){
			cmp = strcmp(head(aux)->no.info, info);
			if(cmp < 0)
				ant = aux;
			else{
				achou = 1;
				existe = cmp==0;
			}
		}
		aux = tail(aux);
	}
	
	if(!existe){
		if(ant == NULL)
			*l = cons(criaAtomo(info), *l);
		else
			ant->no.lista.tail = cons(criaAtomo(info), tail(ant));
	}
}

void insere(ListaGen **l, char info[], int nivel){
	ListaGen *aux;
	
	if(nivel == 1)
		insereOrdenado(l, info);
	else{
		aux = *l;
		while(!nula(aux)){
			if(!atomo(head(aux)))
				insere(&aux->no.lista.head, info, nivel-1);
			aux = tail(aux);
		}
	}
}

int main(){
	ListaGen *l;
	char info[8];
	int nivel;
	
	ListaGen_Init(&l);
	lerLista(&l);
	printf("Elemento e nivel: ");
	scanf("%7s %d", info, &nivel);
	
	if(nivel >= 1)
		insere(&l, info, nivel);
	exibir(l);
	printf("\n");
	destroi(&l);
	
	return 0;
}
