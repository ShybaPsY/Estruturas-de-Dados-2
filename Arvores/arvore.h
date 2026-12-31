#include <stdio.h>
#include <stdlib.h>

struct arvore{
	int info;
	struct arvore *esq, *dir;
};

typedef struct arvore Arvore;

void inicializar(Arvore **raiz){
	*raiz = NULL;
}

Arvore *criaNo(int info){
	Arvore *nova = (Arvore*)malloc(sizeof(Arvore));
	
	nova->info = info;
	nova->esq = NULL;
	nova->dir = NULL;
	return nova;
}

void inserir(Arvore **raiz, int info){
	if(*raiz == NULL)
		*raiz = criaNo(info);
	else{
		if(info < (*raiz)->info)
			inserir(&(*raiz)->esq, info);
		else{
			if(info > (*raiz)->info)
				inserir(&(*raiz)->dir, info);
		}
	}
}

Arvore *busca(Arvore *raiz, int info){
	while(raiz!=NULL && raiz->info!=info){
		if(info < raiz->info)
			raiz = raiz->esq;
		else
			raiz = raiz->dir;
	}
	return raiz;
}

//a arvore sai deitada, a raiz fica na esquerda
void exibir(Arvore *raiz, int nivel){
	int i;
	
	if(raiz!=NULL){
		exibir(raiz->dir, nivel+1);
		for(i=0; i<nivel; i++){
			printf("     ");
		}
		printf("%d\n", raiz->info);
		exibir(raiz->esq, nivel+1);
	}
}

void lerArvore(Arvore **raiz){
	int info;
	
	printf("Valores (0 termina): ");
	scanf("%d", &info);
	while(info != 0){
		inserir(raiz, info);
		scanf("%d", &info);
	}
}

//Exercicio 4 - pos-ordem, so da free no pai depois dos filhos
void tornarVazia(Arvore **raiz){
	if(*raiz!=NULL){
		tornarVazia(&(*raiz)->esq);
		tornarVazia(&(*raiz)->dir);
		free(*raiz);
		*raiz = NULL;
	}
}
