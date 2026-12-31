#include "tad.h"

void lerMatriz(char nome, MatEsp *vetlin[], MatEsp *vetcol[], int nl, int nc){
	int i, j, valor;
	
	printf("Valores da matriz %c (%dx%d):\n", nome, nl, nc);
	for(i=0; i<nl; i++){
		for(j=0; j<nc; j++){
			scanf("%d", &valor);
			inserir(vetlin, vetcol, i, j, valor);
		}
	}
}

int main(){
	MatEsp *linA[MAX], *colA[MAX], *linB[MAX], *colB[MAX], *linC[MAX], *colC[MAX];
	int nlA, ncA, nlB, ncB, lin, col;
	
	inicializar(linA, colA);
	inicializar(linB, colB);
	inicializar(linC, colC);
	
	do{
		printf("Linhas e colunas da matriz A (ate %d): ", MAX);
		scanf("%d %d", &nlA, &ncA);
	}while(nlA<1 || nlA>MAX || ncA<1 || ncA>MAX);
	lerMatriz('A', linA, colA, nlA, ncA);
	
	do{
		printf("Linhas e colunas da matriz B (ate %d): ", MAX);
		scanf("%d %d", &nlB, &ncB);
	}while(nlB<1 || nlB>MAX || ncB<1 || ncB>MAX);
	lerMatriz('B', linB, colB, nlB, ncB);
	
	printf("\nA + B:\n");
	if(nlA==nlB && ncA==ncB){
		somar(linA, linB, linC, colC, nlA);
		exibir(linC, nlA, ncA);
		excluirMatriz(linC, colC);
	}
	else
		printf("As matrizes tem tamanhos diferentes\n");
	
	printf("\nA * B:\n");
	if(ncA == nlB){
		multiplicar(linA, colB, linC, colC, nlA, ncB);
		exibir(linC, nlA, ncB);
	}
	else
		printf("As colunas da A tem que ser iguais as linhas da B\n");
	
	printf("\nPosicao da matriz A para excluir (linha e coluna): ");
	scanf("%d %d", &lin, &col);
	if(lin>=0 && lin<nlA && col>=0 && col<ncA)
		excluir(linA, colA, lin, col);
	exibir(linA, nlA, ncA);
	
	excluirMatriz(linA, colA);
	excluirMatriz(linB, colB);
	excluirMatriz(linC, colC);
	
	return 0;
}
