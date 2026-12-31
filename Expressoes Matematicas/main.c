#include "listagen.h"

int main(){
	char exp[200];
	float resultado;
	
	printf("Expressao (vazio para sair), ex: 2+(3-5*(pow(2,3)-3)-8)\n");
	fgets(exp, 200, stdin);
	exp[strcspn(exp, "\n")] = '\0';
	while(strlen(exp) > 0){
		if(resolve(exp, &resultado))
			printf("Resultado: %g\n\n", resultado);
		else
			printf("Expressao invalida\n\n");
		
		printf("Expressao (vazio para sair)\n");
		fgets(exp, 200, stdin);
		exp[strcspn(exp, "\n")] = '\0';
	}
	
	return 0;
}
