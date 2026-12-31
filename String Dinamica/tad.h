#include <stdio.h>
#include <stdlib.h>

//cada caixa guarda uma letra, as posicoes comecam em 1

struct strDin{
	char letra;
	struct strDin *prox;
};

typedef struct strDin StrDin;

//1
void init(StrDin **str){
	*str = NULL;
}

//2
void reiniciar(StrDin **str){
	StrDin *aux;
	
	while(*str!=NULL){
		aux = *str;
		*str = (*str)->prox;
		free(aux);
	}
}

//3
void exibir(StrDin *str){
	while(str!=NULL){
		printf("%c", str->letra);
		str = str->prox;
	}
}

//4
void exibirInvertida(StrDin *str){
	if(str!=NULL){
		exibirInvertida(str->prox);
		printf("%c", str->letra);
	}
}

//5
int tamanho(StrDin *str){
	int cont = 0;
	
	while(str!=NULL){
		cont++;
		str = str->prox;
	}
	return cont;
}

//6 - insere no fim
void inserirLetra(StrDin **str1, char c){
	StrDin *nova = (StrDin*)malloc(sizeof(StrDin));
	StrDin *aux;
	
	nova->letra = c;
	nova->prox = NULL;
	
	if(*str1 == NULL)
		*str1 = nova;
	else{
		aux = *str1;
		while(aux->prox!=NULL){
			aux = aux->prox;
		}
		aux->prox = nova;
	}
}

//7
void copiar(StrDin *str1, StrDin **str2){
	reiniciar(str2);
	while(str1!=NULL){
		inserirLetra(str2, str1->letra);
		str1 = str1->prox;
	}
}

//8
void concatenar(StrDin *str1, StrDin *str2, StrDin **str3){
	StrDin *resto, *aux;
	
	init(&resto);
	copiar(str1, str3);
	copiar(str2, &resto);
	
	if(*str3 == NULL)
		*str3 = resto;
	else{
		aux = *str3;
		while(aux->prox!=NULL){
			aux = aux->prox;
		}
		aux->prox = resto;
	}
}

//9
void remover(StrDin **str1, int nro, int start){
	StrDin *aux, *ant;
	int pos;
	
	ant = NULL;
	aux = *str1;
	pos = 1;
	while(aux!=NULL && pos<start){
		ant = aux;
		aux = aux->prox;
		pos++;
	}
	
	while(aux!=NULL && nro>0){
		if(ant == NULL)
			*str1 = aux->prox;
		else
			ant->prox = aux->prox;
		free(aux);
		if(ant == NULL)
			aux = *str1;
		else
			aux = ant->prox;
		nro--;
	}
}

//10 - se start passar do fim, a subs vai para o final
void inserirSub(StrDin **str1, StrDin *subs, int start){
	StrDin *copia, *aux, *ultimo;
	int pos;
	
	if(subs!=NULL){
		init(&copia);
		copiar(subs, &copia);
		ultimo = copia;
		while(ultimo->prox!=NULL){
			ultimo = ultimo->prox;
		}
		
		if(*str1==NULL || start<=1){
			ultimo->prox = *str1;
			*str1 = copia;
		}
		else{
			aux = *str1;
			pos = 2;
			while(aux->prox!=NULL && pos<start){
				aux = aux->prox;
				pos++;
			}
			ultimo->prox = aux->prox;
			aux->prox = copia;
		}
	}
}

//11
char menor(StrDin *str1, StrDin *str2){
	while(str1!=NULL && str2!=NULL && str1->letra==str2->letra){
		str1 = str1->prox;
		str2 = str2->prox;
	}
	if(str2 == NULL)
		return 0;
	if(str1 == NULL)
		return 1;
	return str1->letra < str2->letra;
}

//12
char igual(StrDin *str1, StrDin *str2){
	while(str1!=NULL && str2!=NULL && str1->letra==str2->letra){
		str1 = str1->prox;
		str2 = str2->prox;
	}
	return str1==NULL && str2==NULL;
}

//13 - devolve 0 se a subs nao esta na str1
int buscar(StrDin *str1, StrDin *subs){
	StrDin *aux1, *aux2;
	int pos, local;
	
	pos = 1;
	local = 0;
	while(str1!=NULL && subs!=NULL && local==0){
		aux1 = str1;
		aux2 = subs;
		while(aux1!=NULL && aux2!=NULL && aux1->letra==aux2->letra){
			aux1 = aux1->prox;
			aux2 = aux2->prox;
		}
		if(aux2 == NULL)
			local = pos;
		str1 = str1->prox;
		pos++;
	}
	return local;
}
