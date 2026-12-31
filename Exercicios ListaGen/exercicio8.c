#include <stdio.h>
#include <stdlib.h>

//Exercicio 8 - polinomio em que o coeficiente pode ser outro polinomio
//o polinomio e uma lista de variaveis e cada variavel tem a sua lista de termos

//guarda um numero ou outro polinomio
union coeficiente{
	float valor;
	struct ListaGen *lista;
};

struct noVariavel{
	char letra;
	struct ListaGen *termos;
};

struct noTermo{
	int potencia;
	char real; //1 = o coeficiente e um numero, 0 = e um polinomio
	union coeficiente coef;
};

union polinomio{
	struct noVariavel variavel;
	struct noTermo termo;
};

struct ListaGen{
	union polinomio no;
	struct ListaGen *prox;
};

typedef struct ListaGen ListaGen;

ListaGen *criaVariavel(char letra, ListaGen *termos, ListaGen *prox){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->no.variavel.letra = letra;
	nova->no.variavel.termos = termos;
	nova->prox = prox;
	return nova;
}

ListaGen *criaTermo(float valor, int potencia, ListaGen *prox){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->no.termo.real = 1;
	nova->no.termo.coef.valor = valor;
	nova->no.termo.potencia = potencia;
	nova->prox = prox;
	return nova;
}

ListaGen *criaTermoLista(ListaGen *lista, int potencia, ListaGen *prox){
	ListaGen *nova = (ListaGen*)malloc(sizeof(ListaGen));
	
	nova->no.termo.real = 0;
	nova->no.termo.coef.lista = lista;
	nova->no.termo.potencia = potencia;
	nova->prox = prox;
	return nova;
}

//a)
void exibePolinomio(ListaGen *l){
	ListaGen *termo;
	
	while(l!=NULL){
		termo = l->no.variavel.termos;
		while(termo!=NULL){
			if(termo->no.termo.real)
				printf("%g", termo->no.termo.coef.valor);
			else{
				printf("(");
				exibePolinomio(termo->no.termo.coef.lista);
				printf(")");
			}
			if(termo->no.termo.potencia != 0){
				printf("*%c", l->no.variavel.letra);
				if(termo->no.termo.potencia != 1)
					printf("^%d", termo->no.termo.potencia);
			}
			termo = termo->prox;
			if(termo!=NULL)
				printf(" + ");
		}
		l = l->prox;
		if(l!=NULL)
			printf(" + ");
	}
}

float potencia(float base, int exp){
	float resultado = 1;
	
	while(exp > 0){
		resultado = resultado*base;
		exp--;
	}
	return resultado;
}

//b)
float avaliaPolinomio(ListaGen *l, float x, float y, float z){
	ListaGen *termo;
	float soma, coef, valor;
	
	soma = 0;
	while(l!=NULL){
		if(l->no.variavel.letra == 'x')
			valor = x;
		else{
			if(l->no.variavel.letra == 'y')
				valor = y;
			else
				valor = z;
		}
		termo = l->no.variavel.termos;
		while(termo!=NULL){
			if(termo->no.termo.real)
				coef = termo->no.termo.coef.valor;
			else
				coef = avaliaPolinomio(termo->no.termo.coef.lista, x, y, z);
			soma = soma + coef*potencia(valor, termo->no.termo.potencia);
			termo = termo->prox;
		}
		l = l->prox;
	}
	return soma;
}

void destroi(ListaGen **l){
	ListaGen *variavel, *termo;
	
	while(*l!=NULL){
		variavel = *l;
		*l = variavel->prox;
		while(variavel->no.variavel.termos!=NULL){
			termo = variavel->no.variavel.termos;
			variavel->no.variavel.termos = termo->prox;
			if(!termo->no.termo.real)
				destroi(&termo->no.termo.coef.lista);
			free(termo);
		}
		free(variavel);
	}
}

int main(){
	ListaGen *p, *aux1, *aux2;
	
	//(2*x^2 + 1*z^3)*y^2
	aux1 = criaVariavel('x', criaTermo(2, 2, NULL), criaVariavel('z', criaTermo(1, 3, NULL), NULL));
	p = criaVariavel('y', criaTermoLista(aux1, 2, NULL), NULL);
	printf("P = ");
	exibePolinomio(p);
	printf("\nCom x=2, y=5 e z=3: %g\n\n", avaliaPolinomio(p, 2, 5, 3));
	destroi(&p);
	
	//(4*x^3 + (2*x)*y^2)*z^2 + (-8*z^4 + 3*x^5)*z^4
	aux1 = criaVariavel('x', criaTermo(2, 1, NULL), NULL);
	aux1 = criaVariavel('x', criaTermo(4, 3, NULL), criaVariavel('y', criaTermoLista(aux1, 2, NULL), NULL));
	aux2 = criaVariavel('z', criaTermo(-8, 4, NULL), criaVariavel('x', criaTermo(3, 5, NULL), NULL));
	p = criaVariavel('z', criaTermoLista(aux1, 2, criaTermoLista(aux2, 4, NULL)), NULL);
	printf("P = ");
	exibePolinomio(p);
	printf("\nCom x=1, y=2 e z=3: %g\n", avaliaPolinomio(p, 1, 2, 3));
	destroi(&p);
	
	return 0;
}
