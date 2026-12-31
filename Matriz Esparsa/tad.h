#include <stdio.h>
#include <stdlib.h>

#define MAX 20

//pl = proximo na linha, pc = proximo na coluna
struct matEsp{
	int lin, col, valor;
	struct matEsp *pl, *pc;
};

typedef struct matEsp MatEsp;

//a)
void inicializar(MatEsp *vetlin[], MatEsp *vetcol[]){
	int i;
	
	for(i=0; i<MAX; i++){
		vetlin[i] = NULL;
		vetcol[i] = NULL;
	}
}

void verificaOcupado(MatEsp *vetlin[], int lin, int col, MatEsp **aux){
	MatEsp *aux2 = vetlin[lin];
	
	while(aux2!=NULL && col>aux2->col){
		aux2 = aux2->pl;
	}
	if(aux2!=NULL && col==aux2->col)
		*aux = aux2;
	else
		*aux = NULL;
}

//c)
void excluir(MatEsp *vetlin[], MatEsp *vetcol[], int lin, int col){
	MatEsp *aux, *ant;
	
	verificaOcupado(vetlin, lin, col, &aux);
	if(aux!=NULL){
		//desliga da linha
		if(vetlin[lin] == aux)
			vetlin[lin] = aux->pl;
		else{
			ant = vetlin[lin];
			while(ant->pl != aux){
				ant = ant->pl;
			}
			ant->pl = aux->pl;
		}
		//desliga da coluna
		if(vetcol[col] == aux)
			vetcol[col] = aux->pc;
		else{
			ant = vetcol[col];
			while(ant->pc != aux){
				ant = ant->pc;
			}
			ant->pc = aux->pc;
		}
		free(aux);
	}
}

//b) zero nao fica guardado, entao inserir zero e o mesmo que excluir
void inserir(MatEsp *vetlin[], MatEsp *vetcol[], int lin, int col, int valor){
	MatEsp *nova, *aux;
	
	if(valor == 0)
		excluir(vetlin, vetcol, lin, col);
	else{
		verificaOcupado(vetlin, lin, col, &aux);
		if(aux!=NULL)
			aux->valor = valor;
		else{
			nova = (MatEsp*)malloc(sizeof(MatEsp));
			nova->lin = lin;
			nova->col = col;
			nova->valor = valor;
			
			//liga na linha
			if(vetlin[lin]==NULL || col<vetlin[lin]->col){
				nova->pl = vetlin[lin];
				vetlin[lin] = nova;
			}
			else{
				aux = vetlin[lin];
				while(aux->pl!=NULL && aux->pl->col<col){
					aux = aux->pl;
				}
				nova->pl = aux->pl;
				aux->pl = nova;
			}
			
			//liga na coluna
			if(vetcol[col]==NULL || lin<vetcol[col]->lin){
				nova->pc = vetcol[col];
				vetcol[col] = nova;
			}
			else{
				aux = vetcol[col];
				while(aux->pc!=NULL && aux->pc->lin<lin){
					aux = aux->pc;
				}
				nova->pc = aux->pc;
				aux->pc = nova;
			}
		}
	}
}

//d)
void exibir(MatEsp *vetlin[], int nl, int nc){
	int i, j;
	MatEsp *aux;
	
	for(i=0; i<nl; i++){
		for(j=0; j<nc; j++){
			verificaOcupado(vetlin, i, j, &aux);
			if(aux == NULL)
				printf("%d\t", 0);
			else
				printf("%d\t", aux->valor);
		}
		printf("\n");
	}
}

//e) a matriz C tem que estar vazia
void somar(MatEsp *linA[], MatEsp *linB[], MatEsp *linC[], MatEsp *colC[], int nl){
	int i;
	MatEsp *a, *b;
	
	for(i=0; i<nl; i++){
		a = linA[i];
		b = linB[i];
		while(a!=NULL || b!=NULL){
			if(b==NULL || (a!=NULL && a->col<b->col)){
				inserir(linC, colC, i, a->col, a->valor);
				a = a->pl;
			}
			else{
				if(a==NULL || b->col<a->col){
					inserir(linC, colC, i, b->col, b->valor);
					b = b->pl;
				}
				else{
					inserir(linC, colC, i, a->col, a->valor+b->valor);
					a = a->pl;
					b = b->pl;
				}
			}
		}
	}
}

//f) linha da A com coluna da B, so multiplica onde os dois existem
void multiplicar(MatEsp *linA[], MatEsp *colB[], MatEsp *linC[], MatEsp *colC[], int nlA, int ncB){
	int i, j, soma;
	MatEsp *a, *b;
	
	for(i=0; i<nlA; i++){
		for(j=0; j<ncB; j++){
			soma = 0;
			a = linA[i];
			b = colB[j];
			while(a!=NULL && b!=NULL){
				if(a->col == b->lin){
					soma = soma + a->valor*b->valor;
					a = a->pl;
					b = b->pc;
				}
				else{
					if(a->col < b->lin)
						a = a->pl;
					else
						b = b->pc;
				}
			}
			inserir(linC, colC, i, j, soma);
		}
	}
}

//g)
void excluirMatriz(MatEsp *vetlin[], MatEsp *vetcol[]){
	int i;
	MatEsp *aux;
	
	for(i=0; i<MAX; i++){
		while(vetlin[i]!=NULL){
			aux = vetlin[i];
			vetlin[i] = aux->pl;
			free(aux);
		}
		vetcol[i] = NULL;
	}
}
