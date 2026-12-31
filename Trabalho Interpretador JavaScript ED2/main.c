#include "tad.h"
#include "tokens.h"
#include "expressao.h"
#include "execucao.h"
#include "tela.h"

//mostra o erro e a linha dele, ou a mensagem normal
void montarMensagem(Estado *e, char normal[], char msg[]){
	Linha *aux;
	int num;
	
	if(e->erro[0] == '\0')
		strcpy(msg, normal);
	else{
		num = 1;
		aux = e->pPrograma;
		while(aux!=NULL && aux!=e->linhaErro){
			aux = aux->prox;
			num++;
		}
		if(aux == NULL)
			sprintf(msg, "ERRO: %s", e->erro);
		else
			sprintf(msg, "ERRO na linha %d: %s", num, e->erro);
	}
}

void abrir(Estado *e, char msg[]){
	char nomeArq[100];
	
	printf("Arquivo (ex: programas/exemplo1.js): ");
	fflush(stdin);
	fgets(nomeArq, 100, stdin);
	nomeArq[strcspn(nomeArq, "\r\n")] = '\0';
	if(abrirPrograma(e, nomeArq))
		montarMensagem(e, "Programa aberto, F8 para executar", msg);
	else
		sprintf(msg, "Nao foi possivel abrir o arquivo %s", nomeArq);
}

int main(int argc, char *argv[]){
	Estado e;
	char msg[300];
	int tecla;
	
	init(&e);
	strcpy(msg, "F7 para abrir um programa");
	if(argc > 1){
		if(abrirPrograma(&e, argv[1]))
			montarMensagem(&e, "Programa aberto, F8 para executar", msg);
		else
			sprintf(msg, "Nao foi possivel abrir o arquivo %.200s", argv[1]);
	}
	
	do{
		desenharPrograma(&e, msg);
		tecla = lerTecla();
		switch(tecla){
			case 1000+F7:
				abrir(&e, msg);
				break;
			
			case 1000+F8:
				if(e.pPrograma!=NULL && !e.invalido){
					executaPrograma(&e);
					if(e.sair)
						strcpy(msg, "Programa parado");
					else
						montarMensagem(&e, "Programa terminou, F10 mostra a tela e F9 a memoria", msg);
				}
				break;
			
			case 1000+F9:
				mostrarMemoria(&e);
				break;
			
			case 1000+F10:
				mostrarTela(&e);
				break;
		}
	}while(tecla != ESC);
	limparPrograma(&e);
	
	return 0;
}
