//pilha e fila de inteiros, guardam a posicao do no no arquivo ou no vetor

struct caixa{
	int info;
	struct caixa *prox;
};

typedef struct caixa Caixa;

void init(Caixa **c){
	*c = NULL;
}

char isEmpty(Caixa *c){
	return c==NULL;
}

void push(Caixa **p, int info){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	
	nova->info = info;
	nova->prox = *p;
	*p = nova;
}

void enqueue(Caixa **f, int info){
	Caixa *nova = (Caixa*)malloc(sizeof(Caixa));
	Caixa *aux;
	
	nova->info = info;
	nova->prox = NULL;
	
	if(*f == NULL)
		*f = nova;
	else{
		aux = *f;
		while(aux->prox!=NULL){
			aux = aux->prox;
		}
		aux->prox = nova;
	}
}

void pop(Caixa **p, int *info){
	Caixa *aux;
	
	if(*p == NULL)
		*info = -1;
	else{
		aux = *p;
		*p = (*p)->prox;
		*info = aux->info;
		free(aux);
	}
}

//na lista encadeada os dois tiram do inicio
void dequeue(Caixa **f, int *info){
	pop(f, info);
}

int top(Caixa *p){
	if(p == NULL)
		return -1;
	return p->info;
}
