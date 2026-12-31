#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct noLista{
	struct ListaGen *head;
	struct ListaGen *tail;
};

union info{
	char info[8];
	struct noLista lista;
};

struct ListaGen{
	char terminal;
	union info no;
};

typedef struct ListaGen ListaGen;

void ListaGen_Init(ListaGen **l){
	*l = NULL;
}

char nula(ListaGen *l){
	return l==NULL;
}

char atomo(ListaGen *l){
	return !nula(l) && l->terminal;
}

ListaGen *criaAtomo(char info[]){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->terminal = 1;
	strcpy(nova->no.info, info);
	return nova;
}

ListaGen *cons(ListaGen *h, ListaGen *t){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->terminal = 0;
	nova->no.lista.head = h;
	nova->no.lista.tail = t;
	return nova;
}

ListaGen *head(ListaGen *l){
	return l->no.lista.head;
}

ListaGen *tail(ListaGen *l){
	return l->no.lista.tail;
}

void exibir(ListaGen *l){
	if(atomo(l))
		printf("%s", l->no.info);
	else{
		printf("[");
		while(!nula(l)){
			exibir(head(l));
			l = tail(l);
			if(!nula(l))
				printf(",");
		}
		printf("]");
	}
}

void destroi(ListaGen **l){
	if(!nula(*l)){
		if(!atomo(*l)){
			destroi(&(*l)->no.lista.head);
			destroi(&(*l)->no.lista.tail);
		}
		free(*l);
		*l = NULL;
	}
}

//monta a lista a partir do texto, ex: [a,b,[c,d],x]
ListaGen *criar(char str[], int *pos){
	ListaGen *inicio, *fim, *nova, *cabeca;
	char info[8];
	int i;
	
	inicio = fim = NULL;
	(*pos)++; //pula o [
	while(str[*pos]!=']' && str[*pos]!='\0'){
		if(str[*pos]==',' || str[*pos]==' ')
			(*pos)++;
		else{
			if(str[*pos] == '[')
				cabeca = criar(str, pos);
			else{
				i = 0;
				while(str[*pos]!=',' && str[*pos]!=']' && str[*pos]!='[' && str[*pos]!='\0'){
					if(i < 7){
						info[i] = str[*pos];
						i++;
					}
					(*pos)++;
				}
				info[i] = '\0';
				cabeca = criaAtomo(info);
			}
			nova = cons(cabeca, NULL);
			if(inicio == NULL)
				inicio = nova;
			else
				fim->no.lista.tail = nova;
			fim = nova;
		}
	}
	if(str[*pos] == ']')
		(*pos)++;
	return inicio;
}

void lerLista(ListaGen **l){
	char texto[200];
	int pos = 0;
	
	printf("Lista (ex: [x,a,[c,d],[e,a,[f]],b]): ");
	fgets(texto, 200, stdin);
	texto[strcspn(texto, "\n")] = '\0';
	*l = criar(texto, &pos);
}
