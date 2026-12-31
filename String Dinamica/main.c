#include "tad.h"

void lerString(char msg[], StrDin **str){
	char c;
	
	reiniciar(str);
	printf("%s: ", msg);
	scanf("%c", &c);
	while(c != '\n'){
		inserirLetra(str, c);
		scanf("%c", &c);
	}
}

int main(){
	StrDin *str1, *str2, *str3;
	
	init(&str1);
	init(&str2);
	init(&str3);
	
	lerString("String 1", &str1);
	lerString("String 2", &str2);
	
	printf("\nTamanho da string 1: %d\n", tamanho(str1));
	printf("String 1 invertida: ");
	exibirInvertida(str1);
	
	if(igual(str1, str2))
		printf("\nAs duas sao iguais\n");
	else{
		if(menor(str1, str2))
			printf("\nA string 1 e menor\n");
		else
			printf("\nA string 2 e menor\n");
	}
	
	printf("A string 2 comeca na posicao %d da string 1\n", buscar(str1, str2));
	
	concatenar(str1, str2, &str3);
	printf("Concatenadas: ");
	exibir(str3);
	
	remover(&str3, 2, 3);
	printf("\nSem 2 letras a partir da posicao 3: ");
	exibir(str3);
	
	inserirSub(&str3, str2, 3);
	printf("\nCom a string 2 na posicao 3: ");
	exibir(str3);
	printf("\n");
	
	reiniciar(&str1);
	reiniciar(&str2);
	reiniciar(&str3);
	
	return 0;
}
