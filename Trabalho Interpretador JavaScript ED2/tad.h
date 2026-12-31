#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define TAM_TOKEN 300
#define TAM_LINHA 500
#define TAM_NOME 50
#define TAM_TEXTO 300
#define MAX_CHAMADAS 300

// ESTRUTURAS

//lista de listas: na vertical as linhas do programa e na horizontal os tokens de cada uma
struct token{
	char token[TAM_TOKEN];
	struct token *prox;
};

typedef struct token Token;

struct linha{
	int endereco;
	char texto[TAM_LINHA]; //linha original, para mostrar na tela
	Token *pTokens;
	struct linha *ant, *prox;
};

typedef struct linha Linha;

//lista generalizada das expressoes
//valores:    V numero   S texto   B logico   U undefined   A array
//expressao:  O operador   F funcao matematica   P parenteses   I variavel   C chamada de funcao
//            L array escrito no programa   [ posicao do array   . metodo
//            + soma depois de usar (i++)   p soma antes de usar (++i)
//a cabeca dos parenteses e a expressao de dentro e a das funcoes sao os parametros
union info{
	double valor;
	char operador[3];
	char texto[TAM_TEXTO];
	struct vetor *vetor;
};

struct ListaGen{
	char terminal;
	union info no;
	struct ListaGen *cabeca, *cauda;
};

typedef struct ListaGen ListaGen;

//os elementos do array tambem sao nodos da lista generalizada
//duas variaveis podem apontar para o mesmo array, por isso eles so sao apagados no final
struct vetor{
	ListaGen *inicio;
	struct vetor *prox;
};

typedef struct vetor Vetor;

//pilha de variaveis, na chamada de funcao o ponteiro guarda a linha que chamou
struct memoria{
	char identificador[TAM_NOME];
	ListaGen *valor;
	Linha *ponteiro;
	int nivel;
	char constante;
	struct memoria *prox;
};

typedef struct memoria Memoria;

//saida dos console.log
struct tela{
	char texto[80];
	char fimLinha;
	struct tela *prox;
};

typedef struct tela Tela;

struct estado{
	char nomeArq[100];
	char invalido; //1 se o programa tem erro e nem pode comecar
	Linha *pPrograma;
	Memoria *memoria;
	Tela *tela, *fimTela;
	Vetor *vetores;
	Linha *linha; //onde esta a execucao
	Token *token;
	Linha *linhaParada, *ultimaLinha;
	int nivel, chamadas;
	char desvio; //0 = nenhum, R = return, B = break, C = continue
	ListaGen *retorno;
	char erro[150];
	Linha *linhaErro;
	char sair;
};

typedef struct estado Estado;

// ERRO

//guarda so o primeiro erro
void marcarErro(Estado *e, char msg[], char detalhe[]){
	if(e->erro[0] == '\0'){
		sprintf(e->erro, "%.60s %.60s", msg, detalhe);
		e->linhaErro = e->linha;
	}
}

char parou(Estado *e){
	return e->erro[0]!='\0' || e->sair;
}

// LISTA GENERALIZADA

ListaGen *criaNodo(char terminal){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->terminal = terminal;
	nova->no.texto[0] = '\0';
	nova->cabeca = NULL;
	nova->cauda = NULL;
	return nova;
}

ListaGen *criaValor(char terminal, double valor){
	ListaGen *nova = criaNodo(terminal);
	
	nova->no.valor = valor;
	return nova;
}

void destroi(ListaGen **l){
	ListaGen *aux;
	
	while(*l!=NULL){
		aux = *l;
		*l = aux->cauda;
		destroi(&aux->cabeca);
		free(aux);
	}
}

//copia so o valor, a cauda do destino continua a mesma
void copiaValor(ListaGen *destino, ListaGen *origem){
	destino->terminal = origem->terminal;
	destino->no = origem->no;
}

void mudaNumero(ListaGen *no, double valor){
	no->terminal = 'V';
	no->no.valor = valor;
}

void mudaLogico(ListaGen *no, char valor){
	no->terminal = 'B';
	no->no.valor = valor;
}

Vetor *criaVetor(Estado *e, ListaGen *inicio){
	Vetor *nova = (Vetor*)malloc(sizeof(Vetor));
	
	nova->inicio = inicio;
	nova->prox = e->vetores;
	e->vetores = nova;
	return nova;
}

int tamanhoVetor(Vetor *v){
	ListaGen *aux = v->inicio;
	int cont = 0;
	
	while(aux!=NULL){
		cont++;
		aux = aux->cauda;
	}
	return cont;
}

//devolve o elemento da posicao ou NULL
ListaGen *elemento(Vetor *v, double pos){
	ListaGen *aux = v->inicio;
	int i = 0;
	
	if(pos<0 || pos!=floor(pos))
		return NULL;
	while(aux!=NULL && i<pos){
		aux = aux->cauda;
		i++;
	}
	return aux;
}

void inserirFim(Vetor *v, ListaGen *nova){
	ListaGen *aux;
	
	nova->cauda = NULL;
	if(v->inicio == NULL)
		v->inicio = nova;
	else{
		aux = v->inicio;
		while(aux->cauda!=NULL){
			aux = aux->cauda;
		}
		aux->cauda = nova;
	}
}

// PILHA DE VARIAVEIS

void push(Estado *e, char identificador[], ListaGen *valor, Linha *ponteiro){
	Memoria *nova = (Memoria*)malloc(sizeof(Memoria));
	
	sprintf(nova->identificador, "%.49s", identificador);
	nova->valor = valor;
	nova->ponteiro = ponteiro;
	nova->nivel = e->nivel;
	nova->constante = 0;
	nova->prox = e->memoria;
	e->memoria = nova;
}

void pop(Estado *e){
	Memoria *aux;
	
	if(e->memoria!=NULL){
		aux = e->memoria;
		e->memoria = aux->prox;
		destroi(&aux->valor);
		free(aux);
	}
}

//tira as variaveis dos blocos e das funcoes que ja terminaram
void popNivel(Estado *e, int nivel){
	while(e->memoria!=NULL && e->memoria->nivel > nivel){
		pop(e);
	}
	e->nivel = nivel;
}

//variavel global criada sem let dentro de uma funcao, fica junto com as outras globais
void inserirGlobal(Estado *e, char identificador[], ListaGen *valor){
	Memoria *aux, *nova;
	int nivel;
	
	nivel = e->nivel;
	e->nivel = 0;
	push(e, identificador, valor, NULL);
	e->nivel = nivel;
	
	nova = e->memoria;
	if(nova->prox!=NULL && nova->prox->nivel>0){
		e->memoria = nova->prox;
		aux = e->memoria;
		while(aux->prox!=NULL && aux->prox->nivel>0){
			aux = aux->prox;
		}
		nova->prox = aux->prox;
		aux->prox = nova;
	}
}

//procura na funcao atual e depois nas globais, nao enxerga as variaveis de quem chamou
Memoria *buscaVariavel(Estado *e, char identificador[]){
	Memoria *aux, *achou;
	
	aux = e->memoria;
	while(aux!=NULL && aux->valor!=NULL && strcmp(aux->identificador, identificador)!=0){
		aux = aux->prox;
	}
	if(aux!=NULL && aux->valor!=NULL)
		return aux;
	
	achou = NULL;
	while(aux!=NULL){
		if(aux->valor == NULL) //e um [endereco], o que achou antes era de outra funcao
			achou = NULL;
		else{
			if(achou==NULL && strcmp(aux->identificador, identificador)==0)
				achou = aux;
		}
		aux = aux->prox;
	}
	return achou;
}

// TELA (saida do console.log)

void escrever(Estado *e, char texto[], char fimLinha){
	Tela *nova;
	int i, pos;
	
	pos = 0;
	do{
		nova = (Tela*)malloc(sizeof(Tela));
		i = 0;
		while(i<79 && texto[pos]!='\0'){
			nova->texto[i] = texto[pos];
			i++;
			pos++;
		}
		nova->texto[i] = '\0';
		nova->fimLinha = 0;
		nova->prox = NULL;
		if(e->tela == NULL)
			e->tela = nova;
		else
			e->fimTela->prox = nova;
		e->fimTela = nova;
	}while(texto[pos] != '\0');
	nova->fimLinha = fimLinha;
}

// LIMPEZA

void limparExecucao(Estado *e){
	Tela *auxTela;
	Vetor *auxVetor;
	
	while(e->memoria!=NULL){
		pop(e);
	}
	while(e->tela!=NULL){
		auxTela = e->tela;
		e->tela = auxTela->prox;
		free(auxTela);
	}
	while(e->vetores!=NULL){
		auxVetor = e->vetores;
		e->vetores = auxVetor->prox;
		destroi(&auxVetor->inicio);
		free(auxVetor);
	}
	destroi(&e->retorno);
	e->fimTela = NULL;
	e->linha = NULL;
	e->token = NULL;
	e->linhaParada = NULL;
	e->ultimaLinha = NULL;
	e->linhaErro = NULL;
	e->nivel = 0;
	e->chamadas = 0;
	e->desvio = 0;
	e->erro[0] = '\0';
	e->sair = 0;
}

void limparPrograma(Estado *e){
	Linha *auxLinha;
	Token *auxToken;
	
	limparExecucao(e);
	while(e->pPrograma!=NULL){
		auxLinha = e->pPrograma;
		e->pPrograma = auxLinha->prox;
		while(auxLinha->pTokens!=NULL){
			auxToken = auxLinha->pTokens;
			auxLinha->pTokens = auxToken->prox;
			free(auxToken);
		}
		free(auxLinha);
	}
	e->nomeArq[0] = '\0';
	e->invalido = 0;
}

void init(Estado *e){
	e->pPrograma = NULL;
	e->memoria = NULL;
	e->tela = NULL;
	e->vetores = NULL;
	e->retorno = NULL;
	limparPrograma(e);
}
