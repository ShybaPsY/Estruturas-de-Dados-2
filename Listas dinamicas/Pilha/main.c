#include "tad.h"

int main(){
	Caixa *p;
	int info;
	
	init(&p);
	push(&p, 10);
	push(&p, 20);
	push(&p, 30);
	
	printf("Topo: %d\n", top(p));
	while(!isEmpty(p)){
		pop(&p, &info);
		printf("%d ", info);
	}
	printf("\n");
	
	return 0;
}
