#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct registro{
	char autores[100], titulo_livro[100], editora[50];
	int ano, paginas;
};

typedef struct registro Registro;

struct autor{
	char sobrenome[50], nome[50];
	struct autor *prox;
};

typedef struct autor Autor;

//liga o livro com cada um dos seus autores
struct listaAutor{
	Autor *pAutor;
	struct listaAutor *prox;
};

typedef struct listaAutor ListaAutor;

struct livro{
	char titulo[100];
	int ano, paginas;
	ListaAutor *pListaAutor;
	struct livro *ant, *prox;
};

typedef struct livro Livro;

struct editora{
	char editora[50];
	Livro *pLivros;
	struct editora *prox;
};

typedef struct editora Editora;

//devolve a editora, se ainda nao existe cria no fim da lista
Editora *buscaEditora(Editora **pEditora, char nome[]){
	Editora *aux, *nova;
	
	aux = *pEditora;
	while(aux!=NULL && strcmp(aux->editora, nome)!=0){
		aux = aux->prox;
	}
	
	if(aux == NULL){
		nova = (Editora*)malloc(sizeof(Editora));
		strcpy(nova->editora, nome);
		nova->pLivros = NULL;
		nova->prox = NULL;
		if(*pEditora == NULL)
			*pEditora = nova;
		else{
			aux = *pEditora;
			while(aux->prox!=NULL){
				aux = aux->prox;
			}
			aux->prox = nova;
		}
		aux = nova;
	}
	return aux;
}

Autor *buscaAutor(Autor **pAutor, char sobrenome[], char nome[]){
	Autor *aux, *nova;
	
	aux = *pAutor;
	while(aux!=NULL && (strcmp(aux->sobrenome, sobrenome)!=0 || strcmp(aux->nome, nome)!=0)){
		aux = aux->prox;
	}
	
	if(aux == NULL){
		nova = (Autor*)malloc(sizeof(Autor));
		strcpy(nova->sobrenome, sobrenome);
		strcpy(nova->nome, nome);
		nova->prox = NULL;
		if(*pAutor == NULL)
			*pAutor = nova;
		else{
			aux = *pAutor;
			while(aux->prox!=NULL){
				aux = aux->prox;
			}
			aux->prox = nova;
		}
		aux = nova;
	}
	return aux;
}

//copia ate achar um dos separadores, tira os espacos das pontas
void separar(char texto[], int *pos, char sep1, char sep2, char parte[]){
	int i = 0;
	
	while(texto[*pos] == ' '){
		(*pos)++;
	}
	while(texto[*pos]!='\0' && texto[*pos]!=sep1 && texto[*pos]!=sep2){
		if(i < 49){
			parte[i] = texto[*pos];
			i++;
		}
		(*pos)++;
	}
	while(i>0 && parte[i-1]==' '){
		i--;
	}
	parte[i] = '\0';
}

//os autores vem assim: SOBRENOME, Nome; SOBRENOME, Nome
void separarAutores(char autores[], Livro *livro, Autor **pAutor){
	char sobrenome[50], nome[50];
	int pos = 0;
	ListaAutor *nova, *fim;
	
	fim = NULL;
	while(autores[pos] != '\0'){
		separar(autores, &pos, ',', ';', sobrenome);
		nome[0] = '\0';
		if(autores[pos] == ','){
			pos++;
			separar(autores, &pos, ';', ',', nome);
		}
		while(autores[pos]==';' || autores[pos]==',' || autores[pos]==' '){
			pos++;
		}
		
		if(sobrenome[0] != '\0'){
			nova = (ListaAutor*)malloc(sizeof(ListaAutor));
			nova->pAutor = buscaAutor(pAutor, sobrenome, nome);
			nova->prox = NULL;
			if(fim == NULL)
				livro->pListaAutor = nova;
			else
				fim->prox = nova;
			fim = nova;
		}
	}
}

void inserirLivro(Editora **pEditora, Autor **pAutor, Registro reg){
	Editora *editora;
	Livro *nova, *aux;
	
	nova = (Livro*)malloc(sizeof(Livro));
	strcpy(nova->titulo, reg.titulo_livro);
	nova->ano = reg.ano;
	nova->paginas = reg.paginas;
	nova->pListaAutor = NULL;
	nova->ant = NULL;
	nova->prox = NULL;
	separarAutores(reg.autores, nova, pAutor);
	
	editora = buscaEditora(pEditora, reg.editora);
	if(editora->pLivros == NULL)
		editora->pLivros = nova;
	else{
		aux = editora->pLivros;
		while(aux->prox!=NULL){
			aux = aux->prox;
		}
		aux->prox = nova;
		nova->ant = aux;
	}
}

//1
void importarTexto(char nomeTxt[], char nomeDat[]){
	FILE *arq, *arqBin;
	Registro reg;
	
	arq = fopen(nomeTxt, "r");
	if(arq == NULL)
		printf("Nao foi possivel abrir o arquivo %s\n", nomeTxt);
	else{
		arqBin = fopen(nomeDat, "wb");
		while(fscanf(arq, " %99[^|]|%99[^|]|%49[^|]|%d|%d", reg.autores, reg.titulo_livro, reg.editora, &reg.ano, &reg.paginas) == 5){
			fwrite(&reg, sizeof(Registro), 1, arqBin);
		}
		fclose(arqBin);
		fclose(arq);
	}
}

//2
void construir(char nomeDat[], Editora **pEditora, Autor **pAutor){
	FILE *arq;
	Registro reg;
	
	arq = fopen(nomeDat, "rb");
	if(arq != NULL){
		fread(&reg, sizeof(Registro), 1, arq);
		while(!feof(arq)){
			inserirLivro(pEditora, pAutor, reg);
			fread(&reg, sizeof(Registro), 1, arq);
		}
		fclose(arq);
	}
}

void liberarLivro(Livro *livro){
	ListaAutor *aux;
	
	while(livro->pListaAutor!=NULL){
		aux = livro->pListaAutor;
		livro->pListaAutor = aux->prox;
		free(aux);
	}
	free(livro);
}

//3 - o autor continua na lista de autores, mesmo que fique sem livro
char excluirLivro(char nomeDat[], Editora *pEditora, char titulo[]){
	FILE *arq, *novo;
	Registro reg;
	Livro *aux;
	
	aux = NULL;
	while(pEditora!=NULL && aux==NULL){
		aux = pEditora->pLivros;
		while(aux!=NULL && strcmp(aux->titulo, titulo)!=0){
			aux = aux->prox;
		}
		if(aux == NULL)
			pEditora = pEditora->prox;
	}
	if(aux == NULL)
		return 0;
	
	//tira da estrutura
	if(aux->ant == NULL)
		pEditora->pLivros = aux->prox;
	else
		aux->ant->prox = aux->prox;
	if(aux->prox != NULL)
		aux->prox->ant = aux->ant;
	liberarLivro(aux);
	
	//tira do arquivo
	arq = fopen(nomeDat, "rb");
	novo = fopen("novo.dat", "wb");
	fread(&reg, sizeof(Registro), 1, arq);
	while(!feof(arq)){
		if(strcmp(reg.titulo_livro, titulo) != 0)
			fwrite(&reg, sizeof(Registro), 1, novo);
		fread(&reg, sizeof(Registro), 1, arq);
	}
	fclose(arq);
	fclose(novo);
	remove(nomeDat);
	rename("novo.dat", nomeDat);
	return 1;
}

char ehAutor(Livro *livro, Autor *autor){
	ListaAutor *aux = livro->pListaAutor;
	
	while(aux!=NULL && aux->pAutor!=autor){
		aux = aux->prox;
	}
	return aux!=NULL;
}

void exibirLivro(Livro *livro, char editora[]){
	ListaAutor *aux = livro->pListaAutor;
	
	printf("  %s\n", livro->titulo);
	printf("    Editora: %s | Ano: %d | Paginas: %d\n", editora, livro->ano, livro->paginas);
	printf("    Autores: ");
	while(aux!=NULL){
		printf("%s, %s; ", aux->pAutor->sobrenome, aux->pAutor->nome);
		aux = aux->prox;
	}
	printf("\n");
}

//4.1
void livrosPorAutor(Editora *pEditora, Autor *pAutor){
	Editora *auxEditora;
	Livro *auxLivro;
	
	while(pAutor!=NULL){
		printf("\n%s, %s\n", pAutor->sobrenome, pAutor->nome);
		auxEditora = pEditora;
		while(auxEditora!=NULL){
			auxLivro = auxEditora->pLivros;
			while(auxLivro!=NULL){
				if(ehAutor(auxLivro, pAutor))
					exibirLivro(auxLivro, auxEditora->editora);
				auxLivro = auxLivro->prox;
			}
			auxEditora = auxEditora->prox;
		}
		pAutor = pAutor->prox;
	}
}

//4.2
void livrosPorEditora(Editora *pEditora){
	Livro *aux;
	
	while(pEditora!=NULL){
		printf("\n%s\n", pEditora->editora);
		aux = pEditora->pLivros;
		while(aux!=NULL){
			exibirLivro(aux, pEditora->editora);
			aux = aux->prox;
		}
		pEditora = pEditora->prox;
	}
}

//4.3
void autoresSemLivro(Editora *pEditora, Autor *pAutor){
	Editora *auxEditora;
	Livro *auxLivro;
	char achou;
	
	while(pAutor!=NULL){
		achou = 0;
		auxEditora = pEditora;
		while(auxEditora!=NULL && !achou){
			auxLivro = auxEditora->pLivros;
			while(auxLivro!=NULL && !achou){
				achou = ehAutor(auxLivro, pAutor);
				auxLivro = auxLivro->prox;
			}
			auxEditora = auxEditora->prox;
		}
		if(!achou)
			printf("%s, %s\n", pAutor->sobrenome, pAutor->nome);
		pAutor = pAutor->prox;
	}
}

void liberarTudo(Editora **pEditora, Autor **pAutor){
	Editora *auxEditora;
	Livro *auxLivro;
	Autor *auxAutor;
	
	while(*pEditora!=NULL){
		auxEditora = *pEditora;
		while(auxEditora->pLivros!=NULL){
			auxLivro = auxEditora->pLivros;
			auxEditora->pLivros = auxLivro->prox;
			liberarLivro(auxLivro);
		}
		*pEditora = auxEditora->prox;
		free(auxEditora);
	}
	while(*pAutor!=NULL){
		auxAutor = *pAutor;
		*pAutor = auxAutor->prox;
		free(auxAutor);
	}
}
