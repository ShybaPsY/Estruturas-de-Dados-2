#include <stdio.h>
#include <stdlib.h>
#include "tadint.h"

#define TF 127
#define VAZIO 0

//Exercicio 6 - ABB em um vetor de numeros
//filho da esquerda = pai*2+1, filho da direita = pai*2+2
//o 0 marca posicao vazia, entao ele nao pode ser guardado
//com 127 posicoes cabem 7 niveis

void inicializar(int vet[]){
	int i;
	
	for(i=0; i<TF; i++){
		vet[i] = VAZIO;
	}
}

char temNo(int vet[], int pos){
	return pos<TF && vet[pos]!=VAZIO;
}

//a) devolve 0 se ja existe ou se passou do ultimo nivel
char inserir(int vet[], int info){
	int pos = 0;
	
	while(temNo(vet, pos) && vet[pos]!=info){
		if(info < vet[pos])
			pos = pos*2+1;
		else
			pos = pos*2+2;
	}
	if(pos>=TF || vet[pos]==info)
		return 0;
	vet[pos] = info;
	return 1;
}

//b) o vetor ja esta na ordem dos niveis
void porNivel(int vet[]){
	int i;
	
	for(i=0; i<TF; i++){
		if(vet[i] != VAZIO)
			printf("%d ", vet[i]);
	}
	printf("\n");
}

//c)
void preOrdem(int vet[], int pos){
	if(temNo(vet, pos)){
		printf("%d ", vet[pos]);
		preOrdem(vet, pos*2+1);
		preOrdem(vet, pos*2+2);
	}
}

void inOrdem(int vet[], int pos){
	if(temNo(vet, pos)){
		inOrdem(vet, pos*2+1);
		printf("%d ", vet[pos]);
		inOrdem(vet, pos*2+2);
	}
}

void posOrdem(int vet[], int pos){
	if(temNo(vet, pos)){
		posOrdem(vet, pos*2+1);
		posOrdem(vet, pos*2+2);
		printf("%d ", vet[pos]);
	}
}

void preOrdemIterativa(int vet[]){
	Caixa *p;
	int pos;
	
	init(&p);
	push(&p, 0);
	while(!isEmpty(p)){
		pop(&p, &pos);
		while(temNo(vet, pos)){
			printf("%d ", vet[pos]);
			push(&p, pos*2+2);
			pos = pos*2+1;
		}
	}
}

void inOrdemIterativa(int vet[]){
	Caixa *p;
	int pos;
	
	init(&p);
	pos = 0;
	while(temNo(vet, pos) || !isEmpty(p)){
		while(temNo(vet, pos)){
			push(&p, pos);
			pos = pos*2+1;
		}
		pop(&p, &pos);
		printf("%d ", vet[pos]);
		pos = pos*2+2;
	}
}

void posOrdemIterativa(int vet[]){
	Caixa *p;
	int pos, ultimo;
	
	init(&p);
	pos = 0;
	ultimo = -1;
	while(temNo(vet, pos) || !isEmpty(p)){
		while(temNo(vet, pos)){
			push(&p, pos);
			pos = pos*2+1;
		}
		pos = top(p)*2+2;
		if(!temNo(vet, pos) || pos==ultimo){
			pop(&p, &ultimo);
			printf("%d ", vet[ultimo]);
			pos = TF; //nao desce de novo, so volta para o pai
		}
	}
}

int main(){
	int vet[TF], info;
	
	inicializar(vet);
	printf("Valores (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		if(!inserir(vet, info))
			printf("%d nao foi inserido\n", info);
		scanf("%d", &info);
	}
	
	printf("Por nivel: ");
	porNivel(vet);
	printf("Pre-ordem: ");
	preOrdem(vet, 0);
	printf("\nPre-ordem iterativa: ");
	preOrdemIterativa(vet);
	printf("\nIn-ordem: ");
	inOrdem(vet, 0);
	printf("\nIn-ordem iterativa: ");
	inOrdemIterativa(vet);
	printf("\nPos-ordem: ");
	posOrdem(vet, 0);
	printf("\nPos-ordem iterativa: ");
	posOrdemIterativa(vet);
	printf("\n");
	
	return 0;
}
