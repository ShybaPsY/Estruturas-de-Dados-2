//pilha de nos da arvore

struct caixa{
	Arvore *info;
	struct caixa *prox;
};

typedef struct caixa Pilha;

void init(Pilha **p){
	*p = NULL;
}

char isEmpty(Pilha *p){
	return p==NULL;
}

void push(Pilha **p, Arvore *info){
	Pilha *nova = (Pilha*)malloc(sizeof(Pilha));
	
	nova->info = info;
	nova->prox = *p;
	*p = nova;
}

void pop(Pilha **p, Arvore **info){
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

Arvore *top(Pilha *p){
	if(p == NULL)
		return NULL;
	return p->info;
}
