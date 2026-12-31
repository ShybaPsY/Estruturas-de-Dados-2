#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Exercicio 7 - categorias de filmes
//cada categoria e uma lista: o primeiro elemento e o nome e o resto sao as subcategorias
//ex: [Comedia,[Policial],[Romantica]]

struct noLista{
	struct ListaGen *head;
	struct ListaGen *tail;
};

union info{
	char nome[30];
	struct noLista lista;
};

struct ListaGen{
	char terminal;
	union info no;
};

typedef struct ListaGen ListaGen;

char nula(ListaGen *l){
	return l==NULL;
}

ListaGen *head(ListaGen *l){
	return l->no.lista.head;
}

ListaGen *tail(ListaGen *l){
	return l->no.lista.tail;
}

ListaGen *cons(ListaGen *h, ListaGen *t){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->terminal = 0;
	nova->no.lista.head = h;
	nova->no.lista.tail = t;
	return nova;
}

ListaGen *criarCategoria(char *nome){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->terminal = 1;
	strcpy(nova->no.nome, nome);
	return cons(nova, NULL);
}

void destroi(ListaGen **l){
	if(!nula(*l)){
		if(!(*l)->terminal){
			destroi(&(*l)->no.lista.head);
			destroi(&(*l)->no.lista.tail);
		}
		free(*l);
		*l = NULL;
	}
}

void inserirCategoria(ListaGen *pai, ListaGen *filho){
	while(!nula(tail(pai))){
		pai = tail(pai);
	}
	pai->no.lista.tail = cons(filho, NULL);
}

//procura no pai e em todas as subcategorias dele, NULL se nao existe
ListaGen *procurarCategoria(ListaGen *pai, char *nome){
	ListaGen *achou, *aux;
	
	if(strcmp(head(pai)->no.nome, nome) == 0)
		return pai;
	
	achou = NULL;
	aux = tail(pai);
	while(!nula(aux) && achou==NULL){
		achou = procurarCategoria(head(aux), nome);
		aux = tail(aux);
	}
	return achou;
}

//tira a categoria e todas as subcategorias dela, devolve 0 se nao achou
char retirarCategoria(ListaGen *pai, char *nome){
	ListaGen *aux;
	char achou = 0;
	
	while(!nula(tail(pai)) && !achou){
		aux = tail(pai);
		if(strcmp(head(head(aux))->no.nome, nome) == 0){
			pai->no.lista.tail = tail(aux);
			destroi(&aux->no.lista.head);
			free(aux);
			achou = 1;
		}
		else{
			achou = retirarCategoria(head(aux), nome);
			pai = aux;
		}
	}
	return achou;
}

void exibirNivel(ListaGen *pai, int nivel){
	ListaGen *aux;
	int i;
	
	aux = tail(pai);
	while(!nula(aux)){
		for(i=0; i<nivel; i++){
			printf("\t");
		}
		printf("%s\n", head(head(aux))->no.nome);
		exibirNivel(head(aux), nivel+1);
		aux = tail(aux);
	}
}

void exibirCategorias(ListaGen *pai){
	exibirNivel(pai, 0);
}

int main(){
	ListaGen *filmes, *aux;
	
	filmes = criarCategoria("Filmes");
	inserirCategoria(filmes, criarCategoria("Comedia"));
	inserirCategoria(filmes, criarCategoria("Terror"));
	inserirCategoria(filmes, criarCategoria("Acao"));
	inserirCategoria(filmes, criarCategoria("Ficcao Cientifica"));
	
	aux = procurarCategoria(filmes, "Comedia");
	inserirCategoria(aux, criarCategoria("Policial"));
	inserirCategoria(aux, criarCategoria("Romantica"));
	
	aux = procurarCategoria(filmes, "Terror");
	inserirCategoria(aux, criarCategoria("Zumbi"));
	inserirCategoria(aux, criarCategoria("Vampiro"));
	
	inserirCategoria(procurarCategoria(filmes, "Acao"), criarCategoria("Aventura"));
	aux = procurarCategoria(filmes, "Aventura");
	inserirCategoria(aux, criarCategoria("Anime"));
	inserirCategoria(aux, criarCategoria("Militar"));
	
	aux = procurarCategoria(filmes, "Ficcao Cientifica");
	inserirCategoria(aux, criarCategoria("Poderes"));
	inserirCategoria(aux, criarCategoria("Invasao espacial"));
	
	exibirCategorias(filmes);
	
	printf("\nSem Aventura e sem Zumbi:\n");
	retirarCategoria(filmes, "Aventura");
	retirarCategoria(filmes, "Zumbi");
	exibirCategorias(filmes);
	
	if(!retirarCategoria(filmes, "Faroeste"))
		printf("\nFaroeste nao existe\n");
	
	destroi(&filmes);
	return 0;
}
