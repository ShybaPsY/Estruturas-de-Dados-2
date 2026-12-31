#include "tad.h"

int main(){
	Caixa *f;
	int info;
	
	init(&f);
	enqueue(&f, 10);
	enqueue(&f, 20);
	enqueue(&f, 30);
	
	while(!isEmpty(f)){
		dequeue(&f, &info);
		printf("%d ", info);
	}
	printf("\n");
	
	return 0;
}
