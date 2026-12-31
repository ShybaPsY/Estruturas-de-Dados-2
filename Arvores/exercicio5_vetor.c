#include <stdio.h>
#include <stdlib.h>
#include "tadint.h"

#define TF 100
#define NULO -1

//Exercicio 5 - ABB em um vetor de registros
//a raiz e sempre a posicao 0, por isso esq ou dir com 0 quer dizer que nao tem filho

struct no{
	int esq, info, dir;
};

typedef struct no No;

//posicao do filho, troca o 0 por NULO para ficar igual a arvore com ponteiro
int esquerda(No vet[], int pos){
	if(vet[pos].esq == 0)
		return NULO;
	return vet[pos].esq;
}

int direita(No vet[], int pos){
	if(vet[pos].dir == 0)
		return NULO;
	return vet[pos].dir;
}

int raizArvore(int tl){
	if(tl == 0)
		return NULO;
	return 0;
}

//devolve a posicao do no ou NULO, o pai fica em *pai
int busca(No vet[], int tl, int info, int *pai){
	int pos;
	
	*pai = NULO;
	pos = raizArvore(tl);
	while(pos!=NULO && vet[pos].info!=info){
		*pai = pos;
		if(info < vet[pos].info)
			pos = esquerda(vet, pos);
		else
			pos = direita(vet, pos);
	}
	return pos;
}

//a)
void inserir(No vet[], int *tl, int info){
	int pai;
	
	if(*tl<TF && busca(vet, *tl, info, &pai)==NULO){
		vet[*tl].info = info;
		vet[*tl].esq = 0;
		vet[*tl].dir = 0;
		if(pai != NULO){
			if(info < vet[pai].info)
				vet[pai].esq = *tl;
			else
				vet[pai].dir = *tl;
		}
		(*tl)++;
	}
}

//b)
void porNivel(No vet[], int tl){
	Caixa *f;
	int pos;
	
	init(&f);
	if(tl > 0)
		enqueue(&f, 0);
	while(!isEmpty(f)){
		dequeue(&f, &pos);
		printf("%d ", vet[pos].info);
		if(esquerda(vet, pos) != NULO)
			enqueue(&f, esquerda(vet, pos));
		if(direita(vet, pos) != NULO)
			enqueue(&f, direita(vet, pos));
	}
	printf("\n");
}

//c)
void preOrdem(No vet[], int pos){
	if(pos != NULO){
		printf("%d ", vet[pos].info);
		preOrdem(vet, esquerda(vet, pos));
		preOrdem(vet, direita(vet, pos));
	}
}

void inOrdem(No vet[], int pos){
	if(pos != NULO){
		inOrdem(vet, esquerda(vet, pos));
		printf("%d ", vet[pos].info);
		inOrdem(vet, direita(vet, pos));
	}
}

void posOrdem(No vet[], int pos){
	if(pos != NULO){
		posOrdem(vet, esquerda(vet, pos));
		posOrdem(vet, direita(vet, pos));
		printf("%d ", vet[pos].info);
	}
}

void preOrdemIterativa(No vet[], int pos){
	Caixa *p;
	
	init(&p);
	push(&p, pos);
	while(!isEmpty(p)){
		pop(&p, &pos);
		while(pos != NULO){
			printf("%d ", vet[pos].info);
			push(&p, direita(vet, pos));
			pos = esquerda(vet, pos);
		}
	}
}

void inOrdemIterativa(No vet[], int pos){
	Caixa *p;
	
	init(&p);
	while(pos!=NULO || !isEmpty(p)){
		while(pos != NULO){
			push(&p, pos);
			pos = esquerda(vet, pos);
		}
		pop(&p, &pos);
		printf("%d ", vet[pos].info);
		pos = direita(vet, pos);
	}
}

void posOrdemIterativa(No vet[], int pos){
	Caixa *p;
	int ultimo;
	
	init(&p);
	ultimo = NULO;
	while(pos!=NULO || !isEmpty(p)){
		while(pos != NULO){
			push(&p, pos);
			pos = esquerda(vet, pos);
		}
		pos = direita(vet, top(p));
		if(pos==NULO || pos==ultimo){
			pop(&p, &ultimo);
			printf("%d ", vet[ultimo].info);
			pos = NULO;
		}
	}
}

void trocarFilho(No vet[], int pai, int filho, int novo){
	if(vet[pai].esq == filho)
		vet[pai].esq = novo;
	else
		vet[pai].dir = novo;
}

//o ultimo no do vetor vai para o lugar do que saiu, para nao ficar buraco
void tirarPosicao(No vet[], int *tl, int pos){
	int pai, ultimo;
	
	ultimo = *tl-1;
	if(pos != ultimo){
		busca(vet, *tl, vet[ultimo].info, &pai);
		trocarFilho(vet, pai, ultimo, pos);
		vet[pos] = vet[ultimo];
	}
	(*tl)--;
}

//d) devolve 0 se o no nao existe
char excluir(No vet[], int *tl, int info){
	int pos, pai, sub, filho;
	
	pos = busca(vet, *tl, info, &pai);
	if(pos == NULO)
		return 0;
	
	if(vet[pos].esq!=0 && vet[pos].dir!=0){
		//com dois filhos, recebe o maior da esquerda e quem sai e ele
		pai = pos;
		sub = vet[pos].esq;
		while(vet[sub].dir != 0){
			pai = sub;
			sub = vet[sub].dir;
		}
		vet[pos].info = vet[sub].info;
		pos = sub;
	}
	
	if(vet[pos].esq != 0)
		filho = vet[pos].esq;
	else
		filho = vet[pos].dir;
	
	if(pos == 0){ //a raiz nao pode sair da posicao 0
		if(filho == 0)
			*tl = 0;
		else{
			vet[0] = vet[filho];
			tirarPosicao(vet, tl, filho);
		}
	}
	else{
		trocarFilho(vet, pai, pos, filho);
		tirarPosicao(vet, tl, pos);
	}
	return 1;
}

void guardarOrdenado(No vet[], int pos, int ordenado[], int *qtde){
	if(pos != NULO){
		guardarOrdenado(vet, esquerda(vet, pos), ordenado, qtde);
		ordenado[*qtde] = vet[pos].info;
		(*qtde)++;
		guardarOrdenado(vet, direita(vet, pos), ordenado, qtde);
	}
}

void inserirMeio(No vet[], int *tl, int ordenado[], int inicio, int fim){
	int meio;
	
	if(inicio <= fim){
		meio = (inicio+fim)/2;
		inserir(vet, tl, ordenado[meio]);
		inserirMeio(vet, tl, ordenado, inicio, meio-1);
		inserirMeio(vet, tl, ordenado, meio+1, fim);
	}
}

//e) guarda em ordem e monta de novo, sempre comecando pelo do meio
void balancear(No vet[], int *tl){
	int ordenado[TF], qtde;
	
	qtde = 0;
	guardarOrdenado(vet, raizArvore(*tl), ordenado, &qtde);
	*tl = 0;
	inserirMeio(vet, tl, ordenado, 0, qtde-1);
}

//f)
void excluirTodos(int *tl){
	*tl = 0;
}

void exibirVetor(No vet[], int tl){
	int i;
	
	printf("pos\tesq\tinfo\tdir\n");
	for(i=0; i<tl; i++){
		printf("%d\t%d\t%d\t%d\n", i, vet[i].esq, vet[i].info, vet[i].dir);
	}
}

int main(){
	No vet[TF];
	int tl, info, raiz;
	
	tl = 0;
	printf("Valores (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		inserir(vet, &tl, info);
		scanf("%d", &info);
	}
	
	printf("Valores para excluir (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		if(!excluir(vet, &tl, info))
			printf("%d nao existe\n", info);
		scanf("%d", &info);
	}
	exibirVetor(vet, tl);
	
	raiz = raizArvore(tl);
	printf("Por nivel: ");
	porNivel(vet, tl);
	printf("Pre-ordem: ");
	preOrdem(vet, raiz);
	printf("\nPre-ordem iterativa: ");
	preOrdemIterativa(vet, raiz);
	printf("\nIn-ordem: ");
	inOrdem(vet, raiz);
	printf("\nIn-ordem iterativa: ");
	inOrdemIterativa(vet, raiz);
	printf("\nPos-ordem: ");
	posOrdem(vet, raiz);
	printf("\nPos-ordem iterativa: ");
	posOrdemIterativa(vet, raiz);
	
	balancear(vet, &tl);
	printf("\nBalanceada, por nivel: ");
	porNivel(vet, tl);
	
	excluirTodos(&tl);
	printf("Nos depois de excluir todos: %d\n", tl);
	
	return 0;
}
