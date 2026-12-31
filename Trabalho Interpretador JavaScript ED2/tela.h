#include <conio.h>
#include <windows.h>

#define F7 65
#define F8 66
#define F9 67
#define F10 68
#define ENTER 13
#define ESC 27
#define LINHAS_TELA 18
#define LARGURA 76

//as teclas de funcao mandam dois codigos, o primeiro e 0
//soma 1000 para nao confundir com as letras
int lerTecla(){
	int tecla = getch();
	
	if(tecla==0 || tecla==224)
		tecla = getch()+1000;
	return tecla;
}

void cor(int numero){
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), numero);
}

void barra(char titulo[]){
	int i;
	
	printf("+--| %s |", titulo);
	for(i=strlen(titulo)+7; i<LARGURA+3; i++){
		printf("-");
	}
	printf("+\n");
}

//mostra o pedaco do programa em volta da linha atual
void desenharPrograma(Estado *e, char msg[]){
	Linha *linha, *atual;
	char texto[LARGURA+1];
	int i, pos, cont;
	
	system("cls");
	if(e->pPrograma == NULL)
		barra("Nenhum programa aberto");
	else
		barra(e->nomeArq);
	
	atual = e->linhaParada;
	if(atual == NULL)
		atual = e->ultimaLinha;
	if(e->linhaErro != NULL)
		atual = e->linhaErro;
	linha = e->pPrograma;
	if(atual!=NULL){
		linha = atual;
		cont = 0;
		while(linha->ant!=NULL && cont<LINHAS_TELA/2){
			linha = linha->ant;
			cont++;
		}
	}
	
	for(cont=0; cont<LINHAS_TELA; cont++){
		//troca o tab por espacos para nao estragar a borda
		i = 0;
		if(linha!=NULL){
			for(pos=0; linha->texto[pos]!='\0' && i<LARGURA; pos++){
				if(linha->texto[pos] == '\t'){
					do{
						texto[i] = ' ';
						i++;
					}while(i%4!=0 && i<LARGURA);
				}
				else{
					texto[i] = linha->texto[pos];
					i++;
				}
			}
		}
		while(i < LARGURA){
			texto[i] = ' ';
			i++;
		}
		texto[i] = '\0';
		
		printf("|");
		if(linha!=NULL && linha==e->linhaErro)
			cor(79); //fundo vermelho
		else{
			if(linha!=NULL && linha==e->linhaParada)
				cor(112); //fundo claro, linha atual
			else{
				if(linha!=NULL && linha==e->ultimaLinha)
					cor(14); //amarelo, ultima linha executada
			}
		}
		if(linha!=NULL && linha==e->linhaParada)
			printf(">%s ", texto);
		else
			printf(" %s ", texto);
		cor(7);
		printf("|\n");
		if(linha!=NULL)
			linha = linha->prox;
	}
	barra("F7-Abrir  F8-Executar  F9-Memoria RAM  F10-Tela  ESC-Sair");
	printf("%s\n", msg);
}

void esperar(){
	printf("\nAperte uma tecla para voltar");
	lerTecla();
}

//o topo da pilha fica em cima
void mostrarMemoria(Estado *e){
	Memoria *aux;
	ListaGen *elem;
	char texto[TAM_TEXTO];
	int endereco;
	
	system("cls");
	printf("%-6s %-20s %-35s %s\n\n", "&", "identificador", "valor", "ponteiro");
	endereco = 96;
	for(aux=e->memoria; aux!=NULL; aux=aux->prox){
		endereco += 4;
	}
	for(aux=e->memoria; aux!=NULL; aux=aux->prox){
		texto[0] = '\0';
		if(aux->valor == NULL)
			strcpy(texto, "-");
		else{
			if(aux->valor->terminal == 'A'){
				//so uma ideia do array, para caber na linha
				strcpy(texto, "[");
				elem = aux->valor->no.vetor->inicio;
				while(elem!=NULL && strlen(texto)<200){
					if(elem->terminal == 'A')
						strcat(texto, "[...]");
					else{
						if(strlen(texto)+strlen(elem->no.texto)<250 || elem->terminal!='S')
							paraTexto(e, elem, texto);
					}
					elem = elem->cauda;
					if(elem!=NULL)
						strcat(texto, ", ");
				}
				strcat(texto, "]");
			}
			else
				paraTexto(e, aux->valor, texto);
		}
		if(strlen(texto) > 35)
			strcpy(texto+32, "...");
		printf("%-6d %-20.20s %-35s ", endereco, aux->identificador, texto);
		if(aux->ponteiro == NULL)
			printf("NULL");
		else
			printf("[%d]", aux->ponteiro->endereco);
		if(aux == e->memoria)
			printf("  <- topo");
		printf("\n");
		endereco -= 4;
	}
	if(e->memoria == NULL)
		printf("A memoria esta vazia\n");
	esperar();
}

void mostrarTela(Estado *e){
	Tela *aux;
	
	system("cls");
	for(aux=e->tela; aux!=NULL; aux=aux->prox){
		printf("%s", aux->texto);
		if(aux->fimLinha)
			printf("\n");
	}
	esperar();
}

//para antes de executar a linha e espera o ENTER
//sempre = 0 nao para de novo se a linha for a mesma, ex: o comando na mesma linha do for
void passo(Estado *e, char sempre){
	int tecla;
	
	if(!parou(e) && (sempre || e->linha!=e->linhaParada)){
		e->ultimaLinha = e->linhaParada;
		e->linhaParada = e->linha;
		do{
			desenharPrograma(e, "ENTER executa a linha marcada, ESC para o programa");
			tecla = lerTecla();
			switch(tecla){
				case 1000+F9: mostrarMemoria(e); break;
				case 1000+F10: mostrarTela(e); break;
				case ESC: e->sair = 1; break;
			}
		}while(tecla!=ENTER && tecla!=1000+F8 && tecla!=ESC);
	}
}
