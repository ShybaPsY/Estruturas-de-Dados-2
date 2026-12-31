#include <stdio.h>
#include <stdlib.h>
#include "tadint.h"

#define NULO -1

//Exercicio 5 - ABB em arquivo binario
//a raiz e sempre o registro 0, por isso esq ou dir com 0 quer dizer que nao tem filho

struct no{
	int esq, info, dir;
};

typedef struct no No;

int qtdeRegistros(FILE *arq){
	fseek(arq, 0, 2);
	return ftell(arq)/sizeof(No);
}

No ler(FILE *arq, int pos){
	No reg;
	
	fseek(arq, pos*sizeof(No), 0);
	fread(&reg, sizeof(No), 1, arq);
	return reg;
}

void gravar(FILE *arq, int pos, No reg){
	fseek(arq, pos*sizeof(No), 0);
	fwrite(&reg, sizeof(No), 1, arq);
}

//posicao do filho, troca o 0 por NULO para ficar igual a arvore com ponteiro
int esquerda(FILE *arq, int pos){
	No reg = ler(arq, pos);
	
	if(reg.esq == 0)
		return NULO;
	return reg.esq;
}

int direita(FILE *arq, int pos){
	No reg = ler(arq, pos);
	
	if(reg.dir == 0)
		return NULO;
	return reg.dir;
}

int raizArvore(FILE *arq){
	if(qtdeRegistros(arq) == 0)
		return NULO;
	return 0;
}

//devolve a posicao do no ou NULO, o pai fica em *pai
int busca(FILE *arq, int info, int *pai){
	int pos;
	No reg;
	
	*pai = NULO;
	pos = raizArvore(arq);
	if(pos != NULO)
		reg = ler(arq, pos);
	while(pos!=NULO && reg.info!=info){
		*pai = pos;
		if(info < reg.info)
			pos = esquerda(arq, pos);
		else
			pos = direita(arq, pos);
		if(pos != NULO)
			reg = ler(arq, pos);
	}
	return pos;
}

//a)
void inserir(FILE *arq, int info){
	int pai, qtde;
	No reg;
	
	if(busca(arq, info, &pai) == NULO){
		qtde = qtdeRegistros(arq);
		if(pai != NULO){
			reg = ler(arq, pai);
			if(info < reg.info)
				reg.esq = qtde;
			else
				reg.dir = qtde;
			gravar(arq, pai, reg);
		}
		reg.info = info;
		reg.esq = 0;
		reg.dir = 0;
		gravar(arq, qtde, reg);
	}
}

void exibirNo(FILE *arq, int pos){
	No reg = ler(arq, pos);
	
	printf("%d ", reg.info);
}

//b)
void porNivel(FILE *arq){
	Caixa *f;
	int pos;
	
	init(&f);
	if(raizArvore(arq) != NULO)
		enqueue(&f, 0);
	while(!isEmpty(f)){
		dequeue(&f, &pos);
		exibirNo(arq, pos);
		if(esquerda(arq, pos) != NULO)
			enqueue(&f, esquerda(arq, pos));
		if(direita(arq, pos) != NULO)
			enqueue(&f, direita(arq, pos));
	}
	printf("\n");
}

//c)
void preOrdem(FILE *arq, int pos){
	if(pos != NULO){
		exibirNo(arq, pos);
		preOrdem(arq, esquerda(arq, pos));
		preOrdem(arq, direita(arq, pos));
	}
}

void inOrdem(FILE *arq, int pos){
	if(pos != NULO){
		inOrdem(arq, esquerda(arq, pos));
		exibirNo(arq, pos);
		inOrdem(arq, direita(arq, pos));
	}
}

void posOrdem(FILE *arq, int pos){
	if(pos != NULO){
		posOrdem(arq, esquerda(arq, pos));
		posOrdem(arq, direita(arq, pos));
		exibirNo(arq, pos);
	}
}

void preOrdemIterativa(FILE *arq, int pos){
	Caixa *p;
	
	init(&p);
	push(&p, pos);
	while(!isEmpty(p)){
		pop(&p, &pos);
		while(pos != NULO){
			exibirNo(arq, pos);
			push(&p, direita(arq, pos));
			pos = esquerda(arq, pos);
		}
	}
}

void inOrdemIterativa(FILE *arq, int pos){
	Caixa *p;
	
	init(&p);
	while(pos!=NULO || !isEmpty(p)){
		while(pos != NULO){
			push(&p, pos);
			pos = esquerda(arq, pos);
		}
		pop(&p, &pos);
		exibirNo(arq, pos);
		pos = direita(arq, pos);
	}
}

void posOrdemIterativa(FILE *arq, int pos){
	Caixa *p;
	int ultimo;
	
	init(&p);
	ultimo = NULO;
	while(pos!=NULO || !isEmpty(p)){
		while(pos != NULO){
			push(&p, pos);
			pos = esquerda(arq, pos);
		}
		pos = direita(arq, top(p));
		if(pos==NULO || pos==ultimo){
			pop(&p, &ultimo);
			exibirNo(arq, ultimo);
			pos = NULO;
		}
	}
}

void trocarFilho(FILE *arq, int pai, int filho, int novo){
	No reg = ler(arq, pai);
	
	if(reg.esq == filho)
		reg.esq = novo;
	else
		reg.dir = novo;
	gravar(arq, pai, reg);
}

//copia so os primeiros registros, para tirar o ultimo do arquivo
void cortarArquivo(FILE **arq, char nomeArq[], int qtde){
	FILE *novo;
	int i;
	
	novo = fopen("novo.dat", "wb");
	for(i=0; i<qtde; i++){
		gravar(novo, i, ler(*arq, i));
	}
	fclose(novo);
	fclose(*arq);
	remove(nomeArq);
	rename("novo.dat", nomeArq);
	*arq = fopen(nomeArq, "rb+");
}

//o ultimo registro vai para o lugar do que saiu, para nao ficar buraco
void tirarPosicao(FILE **arq, char nomeArq[], int pos){
	int pai, ultimo;
	No reg;
	
	ultimo = qtdeRegistros(*arq)-1;
	if(pos != ultimo){
		reg = ler(*arq, ultimo);
		busca(*arq, reg.info, &pai);
		trocarFilho(*arq, pai, ultimo, pos);
		reg = ler(*arq, ultimo);
		gravar(*arq, pos, reg);
	}
	cortarArquivo(arq, nomeArq, ultimo);
}

//d) devolve 0 se o no nao existe
char excluir(FILE **arq, char nomeArq[], int info){
	int pos, pai, sub, filho;
	No reg, regSub;
	
	pos = busca(*arq, info, &pai);
	if(pos == NULO)
		return 0;
	
	reg = ler(*arq, pos);
	if(reg.esq!=0 && reg.dir!=0){
		//com dois filhos, recebe o maior da esquerda e quem sai e ele
		pai = pos;
		sub = reg.esq;
		regSub = ler(*arq, sub);
		while(regSub.dir != 0){
			pai = sub;
			sub = regSub.dir;
			regSub = ler(*arq, sub);
		}
		reg.info = regSub.info;
		gravar(*arq, pos, reg);
		pos = sub;
		reg = regSub;
	}
	
	if(reg.esq != 0)
		filho = reg.esq;
	else
		filho = reg.dir;
	
	if(pos == 0){ //a raiz nao pode sair do registro 0
		if(filho == 0)
			cortarArquivo(arq, nomeArq, 0);
		else{
			gravar(*arq, 0, ler(*arq, filho));
			tirarPosicao(arq, nomeArq, filho);
		}
	}
	else{
		trocarFilho(*arq, pai, pos, filho);
		tirarPosicao(arq, nomeArq, pos);
	}
	return 1;
}

void guardarOrdenado(FILE *arq, int pos, int ordenado[], int *qtde){
	if(pos != NULO){
		guardarOrdenado(arq, esquerda(arq, pos), ordenado, qtde);
		ordenado[*qtde] = ler(arq, pos).info;
		(*qtde)++;
		guardarOrdenado(arq, direita(arq, pos), ordenado, qtde);
	}
}

void inserirMeio(FILE *arq, int ordenado[], int inicio, int fim){
	int meio;
	
	if(inicio <= fim){
		meio = (inicio+fim)/2;
		inserir(arq, ordenado[meio]);
		inserirMeio(arq, ordenado, inicio, meio-1);
		inserirMeio(arq, ordenado, meio+1, fim);
	}
}

//f)
void excluirTodos(FILE **arq, char nomeArq[]){
	fclose(*arq);
	*arq = fopen(nomeArq, "wb+");
}

//e) guarda em ordem e monta de novo, sempre comecando pelo do meio
void balancear(FILE **arq, char nomeArq[]){
	int *ordenado, qtde;
	
	qtde = qtdeRegistros(*arq);
	if(qtde > 0){
		ordenado = (int*)malloc(qtde*sizeof(int));
		qtde = 0;
		guardarOrdenado(*arq, 0, ordenado, &qtde);
		excluirTodos(arq, nomeArq);
		inserirMeio(*arq, ordenado, 0, qtde-1);
		free(ordenado);
	}
}

void exibirArquivo(FILE *arq){
	int i, qtde;
	No reg;
	
	qtde = qtdeRegistros(arq);
	printf("pos\tesq\tinfo\tdir\n");
	for(i=0; i<qtde; i++){
		reg = ler(arq, i);
		printf("%d\t%d\t%d\t%d\n", i, reg.esq, reg.info, reg.dir);
	}
}

int main(){
	FILE *arq;
	char nomeArq[20] = "arvore.dat";
	int info, raiz;
	
	arq = fopen(nomeArq, "wb+");
	printf("Valores (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		inserir(arq, info);
		scanf("%d", &info);
	}
	
	printf("Valores para excluir (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		if(!excluir(&arq, nomeArq, info))
			printf("%d nao existe\n", info);
		scanf("%d", &info);
	}
	exibirArquivo(arq);
	
	raiz = raizArvore(arq);
	printf("Por nivel: ");
	porNivel(arq);
	printf("Pre-ordem: ");
	preOrdem(arq, raiz);
	printf("\nPre-ordem iterativa: ");
	preOrdemIterativa(arq, raiz);
	printf("\nIn-ordem: ");
	inOrdem(arq, raiz);
	printf("\nIn-ordem iterativa: ");
	inOrdemIterativa(arq, raiz);
	printf("\nPos-ordem: ");
	posOrdem(arq, raiz);
	printf("\nPos-ordem iterativa: ");
	posOrdemIterativa(arq, raiz);
	
	balancear(&arq, nomeArq);
	printf("\nBalanceada, por nivel: ");
	porNivel(arq);
	
	excluirTodos(&arq, nomeArq);
	printf("Nos depois de excluir todos: %d\n", qtdeRegistros(arq));
	fclose(arq);
	
	return 0;
}
