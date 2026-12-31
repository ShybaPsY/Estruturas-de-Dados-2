#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

//V = valor, O = operador, F = funcao
//a cabeca do V e a expressao dos parenteses e a cabeca da F sao os parametros

union info{
	float valor;
	char operador;
	char funcao[5];
};

struct ListaGen{
	char terminal;
	union info no;
	struct ListaGen *cabeca, *cauda;
};

typedef struct ListaGen ListaGen;

ListaGen *constroi(char exp[], int *pos, char *erro);

ListaGen *criaNodo(char terminal){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->terminal = terminal;
	nova->cabeca = NULL;
	nova->cauda = NULL;
	return nova;
}

ListaGen *criaValor(float valor){
	ListaGen *nova = criaNodo('V');
	
	nova->no.valor = valor;
	return nova;
}

ListaGen *criaOperador(char operador){
	ListaGen *nova = criaNodo('O');
	
	nova->no.operador = operador;
	return nova;
}

void destroi(ListaGen **l){
	if(*l!=NULL){
		destroi(&(*l)->cabeca);
		destroi(&(*l)->cauda);
		free(*l);
		*l = NULL;
	}
}

void exibir(ListaGen *l){
	ListaGen *aux;
	
	while(l!=NULL){
		if(l->terminal == 'O')
			printf("%c", l->no.operador);
		else{
			if(l->terminal == 'F'){
				printf("%s(", l->no.funcao);
				aux = l->cabeca;
				while(aux!=NULL){
					if(aux->cabeca == NULL)
						printf("%g", aux->no.valor);
					else
						exibir(aux->cabeca);
					aux = aux->cauda;
					if(aux!=NULL)
						printf(",");
				}
				printf(")");
			}
			else{
				if(l->cabeca == NULL)
					printf("%g", l->no.valor);
				else{
					printf("(");
					exibir(l->cabeca);
					printf(")");
				}
			}
		}
		l = l->cauda;
	}
}

void pulaEspaco(char exp[], int *pos){
	while(exp[*pos] == ' '){
		(*pos)++;
	}
}

ListaGen *lerNumero(char exp[], int *pos){
	char num[30];
	int i = 0;
	
	while((isdigit(exp[*pos]) || exp[*pos]=='.') && i<29){
		num[i] = exp[*pos];
		i++;
		(*pos)++;
	}
	num[i] = '\0';
	return criaValor(atof(num));
}

int qtdeParametros(char funcao[]){
	if(strcmp(funcao, "pow") == 0)
		return 2;
	if(strcmp(funcao, "sqrt")==0 || strcmp(funcao, "sin")==0 || strcmp(funcao, "cos")==0)
		return 1;
	return 0;
}

ListaGen *lerFuncao(char exp[], int *pos, char *erro){
	ListaGen *nova, *param, *aux, *fim;
	int i, qtde;
	char separador;
	
	nova = criaNodo('F');
	i = 0;
	while(isalpha(exp[*pos]) && i<4){
		nova->no.funcao[i] = exp[*pos];
		i++;
		(*pos)++;
	}
	nova->no.funcao[i] = '\0';
	pulaEspaco(exp, pos);
	
	if(qtdeParametros(nova->no.funcao)==0 || exp[*pos]!='(')
		*erro = 1;
	else{
		qtde = 0;
		fim = NULL;
		do{
			(*pos)++; //pula o ( ou a virgula
			aux = constroi(exp, pos, erro);
			if(aux!=NULL && aux->cauda==NULL && aux->terminal=='V' && aux->cabeca==NULL)
				param = aux; //e so um numero
			else{
				param = criaValor(0);
				param->cabeca = aux;
			}
			if(fim == NULL)
				nova->cabeca = param;
			else
				fim->cauda = param;
			fim = param;
			qtde++;
			separador = exp[*pos];
		}while(separador==',' && !*erro);
		
		if(separador!=')' || qtde!=qtdeParametros(nova->no.funcao))
			*erro = 1;
		else
			(*pos)++;
	}
	return nova;
}

ListaGen *lerValor(char exp[], int *pos, char *erro){
	ListaGen *nova;
	
	nova = NULL;
	pulaEspaco(exp, pos);
	if(isdigit(exp[*pos]) || exp[*pos]=='.')
		nova = lerNumero(exp, pos);
	else{
		if(exp[*pos] == '('){
			(*pos)++;
			nova = criaValor(0);
			nova->cabeca = constroi(exp, pos, erro);
			if(exp[*pos] == ')')
				(*pos)++;
			else
				*erro = 1;
		}
		else{
			if(exp[*pos] == '-'){
				(*pos)++;
				if(isdigit(exp[*pos]) || exp[*pos]=='.'){
					nova = lerNumero(exp, pos);
					nova->no.valor = -nova->no.valor;
				}
				else{ //-(2+3) vira (0-(2+3))
					nova = criaValor(0);
					nova->cabeca = criaValor(0);
					nova->cabeca->cauda = criaOperador('-');
					nova->cabeca->cauda->cauda = lerValor(exp, pos, erro);
				}
			}
			else{
				if(isalpha(exp[*pos]))
					nova = lerFuncao(exp, pos, erro);
				else
					*erro = 1;
			}
		}
	}
	return nova;
}

//a) constroi ate acabar o texto ou os parenteses
ListaGen *constroi(char exp[], int *pos, char *erro){
	ListaGen *inicio, *fim, *nova;
	char esperaValor;
	
	inicio = fim = NULL;
	esperaValor = 1;
	pulaEspaco(exp, pos);
	while(!*erro && exp[*pos]!='\0' && exp[*pos]!=')' && exp[*pos]!=','){
		if(esperaValor)
			nova = lerValor(exp, pos, erro);
		else{
			nova = criaOperador(exp[*pos]);
			if(exp[*pos]!='+' && exp[*pos]!='-' && exp[*pos]!='*' && exp[*pos]!='/')
				*erro = 1;
			(*pos)++;
		}
		if(inicio == NULL)
			inicio = nova;
		else
			fim->cauda = nova;
		fim = nova;
		esperaValor = !esperaValor;
		pulaEspaco(exp, pos);
	}
	if(esperaValor) //ficou vazio ou terminou em operador
		*erro = 1;
	return inicio;
}

float calcula(float a, char operador, float b, char *erro){
	float resultado = 0;
	
	switch(operador){
		case '+': resultado = a+b; break;
		case '-': resultado = a-b; break;
		case '*': resultado = a*b; break;
		case '/':
			if(b == 0)
				*erro = 1;
			else
				resultado = a/b;
			break;
	}
	return resultado;
}

//resolve so os operadores op1 e op2, da esquerda para a direita
//cada conta tira dois nodos da lista e o resultado fica no primeiro
void podaOperadores(ListaGen *l, char op1, char op2, char *erro){
	ListaGen *operador, *valor;
	
	while(l->cauda!=NULL){
		operador = l->cauda;
		valor = operador->cauda;
		if(operador->no.operador==op1 || operador->no.operador==op2){
			l->no.valor = calcula(l->no.valor, operador->no.operador, valor->no.valor, erro);
			l->cauda = valor->cauda;
			free(operador);
			free(valor);
		}
		else
			l = valor;
	}
}

void podaLista(ListaGen *l, char *erro){
	podaOperadores(l, '*', '/', erro);
	podaOperadores(l, '+', '-', erro);
}

//troca a cabeca do nodo pelo resultado dela
void podaCabeca(ListaGen *l, char *erro){
	float valor, x, y;
	
	if(l->terminal == 'V'){
		podaLista(l->cabeca, erro);
		valor = l->cabeca->no.valor;
	}
	else{
		x = l->cabeca->no.valor;
		valor = 0;
		if(strcmp(l->no.funcao, "pow") == 0){
			y = l->cabeca->cauda->no.valor;
			valor = pow(x, y);
		}
		if(strcmp(l->no.funcao, "sqrt") == 0)
			valor = sqrt(x);
		if(strcmp(l->no.funcao, "sin") == 0)
			valor = sin(x);
		if(strcmp(l->no.funcao, "cos") == 0)
			valor = cos(x);
		if(isnan(valor) || isinf(valor)) //raiz de negativo, pow(0,-1)
			*erro = 1;
	}
	destroi(&l->cabeca);
	l->terminal = 'V';
	l->no.valor = valor;
}

int profundidade(ListaGen *l){
	int maior, aux;
	
	maior = 0;
	while(l!=NULL){
		aux = profundidade(l->cabeca);
		if(aux > maior)
			maior = aux;
		l = l->cauda;
	}
	return maior+1;
}

void podaNivel(ListaGen *l, int nivel, char *erro){
	while(l!=NULL){
		if(l->cabeca!=NULL){
			if(nivel == 1)
				podaCabeca(l, erro);
			else
				podaNivel(l->cabeca, nivel-1, erro);
		}
		l = l->cauda;
	}
}

//b) comeca pelos parenteses mais internos, devolve 0 se a expressao tem erro
char resolve(char exp[], float *resultado){
	ListaGen *l;
	int pos, nivel;
	char erro;
	
	pos = 0;
	erro = 0;
	l = constroi(exp, &pos, &erro);
	if(exp[pos] != '\0')
		erro = 1;
	
	if(!erro){
		printf("Lista: ");
		exibir(l);
		printf("\n");
		//profundidade conta a cabeca NULL do ultimo nivel, por isso o -2
		nivel = profundidade(l)-2;
		while(nivel>=1 && !erro){
			podaNivel(l, nivel, &erro);
			if(!erro){
				printf("Podando: ");
				exibir(l);
				printf("\n");
			}
			nivel--;
		}
		if(!erro)
			podaLista(l, &erro);
		*resultado = l->no.valor;
	}
	destroi(&l);
	return !erro;
}
