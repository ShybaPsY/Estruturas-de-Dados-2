#include "tad.h"

int main(){
	Caixa *f;
	int info, prioridade;
	
	init(&f);
	enqueue(&f, 10, 2);
	enqueue(&f, 20, 3);
	enqueue(&f, 30, 1);
	enqueue(&f, 40, 2);
	enqueue(&f, 50, 1);
	
	while(!isEmpty(f)){
		dequeue(&f, &info, &prioridade);
		printf("%d (prioridade %d)\n", info, prioridade);
	}
	
	return 0;
}
