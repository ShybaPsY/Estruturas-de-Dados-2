#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct noLista{
    ListaGen *tail;
    ListaGen *head;
}

union info{
    char info[8];
    struct noLista lista;
}

struct ListaGen{
    char terminal;
    union info no;
}

void ListaGen_Init(ListaGen **L){
    *L=NULL;
}

void 
asd
typedef struct ListaGen ListaGen;

int main(){
    ListaGen *l = (ListaGen *)malloc(sizeof(ListaGen));



    return 0;
}