#include <stdio.h>
#include <stdlib.h>

struct avl{
	int info;
	struct avl *esq, *dir;
};

typedef struct avl Avl;

//a pilha guarda o endereco do ponteiro que liga cada no, igual o **raiz da recursiva
struct caixa{
	Avl **info;
	struct caixa *prox;
};

typedef struct caixa Pilha;

void init(Pilha **p){
	*p = NULL;
}

char isEmpty(Pilha *p){
	return p==NULL;
}

void push(Pilha **p, Avl **info){
	Pilha *nova = (Pilha*)malloc(sizeof(Pilha));
	
	nova->info = info;
	nova->prox = *p;
	*p = nova;
}

void pop(Pilha **p, Avl ***info){
	Pilha *aux;
	
	if(*p == NULL)
		*info = NULL;
	else{
		aux = *p;
		*p = (*p)->prox;
		*info = aux->info;
		free(aux);
	}
}

Avl **top(Pilha *p){
	if(p == NULL)
		return NULL;
	return p->info;
}

Avl *criaNo(int info){
	Avl *nova = (Avl*)malloc(sizeof(Avl));
	
	nova->info = info;
	nova->esq = NULL;
	nova->dir = NULL;
	return nova;
}

int altura(Avl *raiz){
	int esq, dir;
	
	if(raiz == NULL)
		return 0;
	esq = altura(raiz->esq);
	dir = altura(raiz->dir);
	if(esq > dir)
		return esq+1;
	return dir+1;
}

//fator de balanceamento
int fb(Avl *raiz){
	return altura(raiz->dir)-altura(raiz->esq);
}

void rotacaoEsquerda(Avl **raiz){
	Avl *aux = (*raiz)->dir;
	
	(*raiz)->dir = aux->esq;
	aux->esq = *raiz;
	*raiz = aux;
}

void rotacaoDireita(Avl **raiz){
	Avl *aux = (*raiz)->esq;
	
	(*raiz)->esq = aux->dir;
	aux->dir = *raiz;
	*raiz = aux;
}

void balancear(Avl **raiz){
	int fator = fb(*raiz);
	
	if(fator > 1){
		if(fb((*raiz)->dir) < 0) //rotacao dupla
			rotacaoDireita(&(*raiz)->dir);
		rotacaoEsquerda(raiz);
	}
	else{
		if(fator < -1){
			if(fb((*raiz)->esq) > 0)
				rotacaoEsquerda(&(*raiz)->esq);
			rotacaoDireita(raiz);
		}
	}
}

//Exercicio 7
void inserirRecursivo(Avl **raiz, int info){
	if(*raiz == NULL)
		*raiz = criaNo(info);
	else{
		if(info != (*raiz)->info){
			if(info < (*raiz)->info)
				inserirRecursivo(&(*raiz)->esq, info);
			else
				inserirRecursivo(&(*raiz)->dir, info);
			balancear(raiz);
		}
	}
}

//balanceia o caminho todo, de baixo para cima
void balancearCaminho(Pilha **p){
	Avl **aux;
	
	while(!isEmpty(*p)){
		pop(p, &aux);
		if(*aux != NULL)
			balancear(aux);
	}
}

void inserirIterativo(Avl **raiz, int info){
	Pilha *p;
	
	init(&p);
	while(*raiz!=NULL && (*raiz)->info!=info){
		push(&p, raiz);
		if(info < (*raiz)->info)
			raiz = &(*raiz)->esq;
		else
			raiz = &(*raiz)->dir;
	}
	if(*raiz == NULL)
		*raiz = criaNo(info);
	balancearCaminho(&p);
}

//Exercicio 8
//com dois filhos o no recebe o maior da esquerda e depois exclui ele de la
void excluirRecursivo(Avl **raiz, int info){
	Avl *aux;
	
	if(*raiz != NULL){
		if(info < (*raiz)->info)
			excluirRecursivo(&(*raiz)->esq, info);
		else{
			if(info > (*raiz)->info)
				excluirRecursivo(&(*raiz)->dir, info);
			else{
				if((*raiz)->esq!=NULL && (*raiz)->dir!=NULL){
					aux = (*raiz)->esq;
					while(aux->dir != NULL){
						aux = aux->dir;
					}
					(*raiz)->info = aux->info;
					excluirRecursivo(&(*raiz)->esq, aux->info);
				}
				else{
					aux = *raiz;
					if(aux->esq != NULL)
						*raiz = aux->esq;
					else
						*raiz = aux->dir;
					free(aux);
				}
			}
		}
		if(*raiz != NULL)
			balancear(raiz);
	}
}

void excluirIterativo(Avl **raiz, int info){
	Pilha *p;
	Avl *no, *aux;
	
	init(&p);
	while(*raiz!=NULL && (*raiz)->info!=info){
		push(&p, raiz);
		if(info < (*raiz)->info)
			raiz = &(*raiz)->esq;
		else
			raiz = &(*raiz)->dir;
	}
	
	if(*raiz != NULL){
		no = *raiz;
		if(no->esq!=NULL && no->dir!=NULL){
			push(&p, raiz);
			raiz = &no->esq;
			while((*raiz)->dir != NULL){
				push(&p, raiz);
				raiz = &(*raiz)->dir;
			}
			no->info = (*raiz)->info;
		}
		aux = *raiz;
		if(aux->esq != NULL)
			*raiz = aux->esq;
		else
			*raiz = aux->dir;
		free(aux);
	}
	balancearCaminho(&p);
}

//a arvore sai deitada, a raiz fica na esquerda
void exibir(Avl *raiz, int nivel){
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

void tornarVazia(Avl **raiz){
	if(*raiz!=NULL){
		tornarVazia(&(*raiz)->esq);
		tornarVazia(&(*raiz)->dir);
		free(*raiz);
		*raiz = NULL;
	}
}
