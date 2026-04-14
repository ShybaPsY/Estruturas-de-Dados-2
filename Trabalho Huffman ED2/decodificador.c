#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PALAVRAS 1000
#define TAM_PALAVRA 50
#define TAM_CODIGO 50

//ESTRUTURAS
typedef struct {
    int simbolo;
    char palavra[TAM_PALAVRA];
    int frequencia;
    char codigoHuffman[TAM_CODIGO];
} RegistroPalavra;

typedef struct NoArvore {
    int simbolo;
    struct NoArvore *esq;
    struct NoArvore *dir;
} NoArvore;

typedef union {
    unsigned char byte;
    struct {
        unsigned char b0:1;
        unsigned char b1:1;
        unsigned char b2:1;
        unsigned char b3:1;
        unsigned char b4:1;
        unsigned char b5:1;
        unsigned char b6:1;
        unsigned char b7:1;
    } bits;
} ByteBits;

//FUNÇÕES
int carregarTabelaBinario(RegistroPalavra tabelaPalavras[], int *totalPalavras);
NoArvore* reconstruirArvore(RegistroPalavra tabelaPalavras[], int totalPalavras);
void inserirCodigoNaArvore(NoArvore **raiz, char codigo[], int simbolo);
NoArvore* criarNo(int simbolo);
void decodificarArquivo(NoArvore *raizHuffman, RegistroPalavra tabelaPalavras[]);
void exibirCodigos(NoArvore *no, RegistroPalavra tabelaPalavras[]);
void exibirArvore(NoArvore *no);
void exibirArvoreComDirecao(NoArvore *no, char direcao, RegistroPalavra tabelaPalavras[]);
void exibirTabela(RegistroPalavra tabelaPalavras[], int totalPalavras);

NoArvore* criarNo(int simbolo) {
    NoArvore *novo;
    novo = (NoArvore*)malloc(sizeof(NoArvore));
    novo->simbolo = simbolo;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

int carregarTabelaBinario(RegistroPalavra tabelaPalavras[], int *totalPalavras) {
    FILE *arquivo;
    int sucesso;

    arquivo = fopen("registros.bin", "rb");
    sucesso = 0;

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo 'registros.bin'!\n");
        printf("Execute o programa codificador primeiro.\n");
    }
	else {
        fread(totalPalavras, sizeof(int), 1, arquivo);
        fread(tabelaPalavras, sizeof(RegistroPalavra), *totalPalavras, arquivo);
        fclose(arquivo);
        printf("Tabela carregada: %d palavras\n", *totalPalavras);
        sucesso = 1;
    }

    return sucesso;
}

void inserirCodigoNaArvore(NoArvore **raiz, char codigo[], int simbolo) {
    NoArvore *atual;
    int i;

    if (*raiz == NULL) {
        *raiz = criarNo(-1);
    }

    atual = *raiz;

    for (i = 0; codigo[i] != '\0'; i++) {
        if (codigo[i] == '0') {
            if (atual->esq == NULL) {
                atual->esq = criarNo(-1);
            }
            atual = atual->esq;
        }
		else if (codigo[i] == '1') {
        	if (atual->dir == NULL) {
                atual->dir = criarNo(-1);
            }
            atual = atual->dir;
        }
    }

    atual->simbolo = simbolo;
}

NoArvore* reconstruirArvore(RegistroPalavra tabelaPalavras[], int totalPalavras) {
    int i;
    NoArvore *raiz = NULL;

    printf("\nReconstruindo arvore de Huffman...\n");

    for (i = 0; i < totalPalavras; i++) {
        inserirCodigoNaArvore(&raiz, tabelaPalavras[i].codigoHuffman, tabelaPalavras[i].simbolo);
    }

    printf("Arvore reconstruida!\n");

    return raiz;
}

void exibirCodigos(NoArvore *no, RegistroPalavra tabelaPalavras[]) {
    static char d[256];
    static int t = -1;

    if (no != NULL) {
	    if (no->esq == NULL && no->dir == NULL) {
	        char palavraExibir[25];
	        if (strcmp(tabelaPalavras[no->simbolo].palavra, " ") == 0) {
	            strcpy(palavraExibir, "[ESPACO]");
	        }
			else{
	            strcpy(palavraExibir, tabelaPalavras[no->simbolo].palavra);
	        }
	        printf("%s: %.*s\n", palavraExibir, t + 1, d);
	    }
		else{
	        t++;
	        d[t] = '0';
	        exibirCodigos(no->esq, tabelaPalavras);
	        d[t] = '1';
	        exibirCodigos(no->dir, tabelaPalavras);
	        t--;
	    }
	}
}

void exibirArvoreComDirecao(NoArvore *no, char direcao, RegistroPalavra tabelaPalavras[]) {
    static int n = -1;
    int i;

    if (no != NULL) {
	    n++;
	    exibirArvoreComDirecao(no->dir, '/', tabelaPalavras); //pra ele ir pra direita
	
	    for (i = 0; i < 5 * n; i++) {
	        printf(" ");
	    }
	
	    if (direcao != ' ') {
	        printf("%c", direcao); //printar a direção que veio
	    }
	
	    if (no->simbolo == -1) {
	        printf("(<)\n"); // simbolo < pra significar que tem 2 filhos
	    }
	    else {
	        char palavraExibir[25];
	        if (strcmp(tabelaPalavras[no->simbolo].palavra, " ") == 0) {
	            strcpy(palavraExibir, "[ESP]");
	        }
	        else {
	            strcpy(palavraExibir, tabelaPalavras[no->simbolo].palavra);
	        }
	        printf("(%s,%d)\n", palavraExibir, tabelaPalavras[no->simbolo].frequencia);
	    }
	
	    exibirArvoreComDirecao(no->esq, '\\', tabelaPalavras);  // pra ir pra esquerda, como não da pra colocar só um \ por que é comando, tem que colocar \\ ou 92
	    n--;
	}
}


void decodificarArquivo(NoArvore *raizHuffman, RegistroPalavra tabelaPalavras[]) {
    FILE *arquivo;
    char fraseDecodificada[10000];
    NoArvore *atual;
    int numBits, bitsLidos, bit, i, j;
    ByteBits byteAtual;

    arquivo = fopen("codificado.bin", "rb");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo 'codificado.bin'!\n");
        printf("Execute o programa codificador primeiro.\n");
    }
    else{
    	fread(&numBits, sizeof(int), 1, arquivo);
	
	    printf("\nDecodificando arquivo (%d bits)...\n", numBits);
	
	    fraseDecodificada[0] = '\0';
	    atual = raizHuffman;
	    bitsLidos = 0;
	
	    while (bitsLidos < numBits) {
	        if (fread(&byteAtual.byte, sizeof(unsigned char), 1, arquivo) != 1) {
	            bitsLidos = numBits;
	        }
	        else {
	            for (i = 7; i >= 0 && bitsLidos < numBits; i--) {
	                if (i == 7) bit = byteAtual.bits.b7;
	                else if (i == 6) bit = byteAtual.bits.b6;
	                else if (i == 5) bit = byteAtual.bits.b5;
	                else if (i == 4) bit = byteAtual.bits.b4;
	                else if (i == 3) bit = byteAtual.bits.b3;
	                else if (i == 2) bit = byteAtual.bits.b2;
	                else if (i == 1) bit = byteAtual.bits.b1;
	                else bit = byteAtual.bits.b0;
	
	                if (bit == 0) {
	                    atual = atual->esq;
	                }
	                else {
	                    atual = atual->dir;
	                }
	
	                bitsLidos++;
	
	                if (atual != NULL && atual->esq == NULL && atual->dir == NULL) {
	                    strcat(fraseDecodificada, tabelaPalavras[atual->simbolo].palavra);
	                    atual = raizHuffman;
	                }
	            }
	        }
	    }
	
	    fclose(arquivo);
	
	    printf("\n=== FRASE DECODIFICADA ===\n");
	    printf("%s\n", fraseDecodificada);
	    printf("\n");
    }
}

void exibirTabela(RegistroPalavra tabelaPalavras[], int totalPalavras) {
    int i;
    char palavraExibir[25];

    printf("\n=== TABELA DE PALAVRAS CARREGADA ===\n");
    printf("%-8s %-20s %-12s %-20s\n", "Simbolo", "Palavra", "Frequencia", "Codigo"); //os %-20 , %-8 é pra dar o espaçamento de 20 caracteres, 8 caracteres, e dps vem o tipo do caractere que vc quer colocar d(int), s(string)
    printf("----------------------------------------------------------------\n");

    for (i = 0; i < totalPalavras; i++) {
        if (strcmp(tabelaPalavras[i].palavra, " ") == 0) {
            strcpy(palavraExibir, "[ESPACO]");
        }
		else{
            strcpy(palavraExibir, tabelaPalavras[i].palavra);
        }

        printf("%-8d %-20s %-12d %-20s\n", tabelaPalavras[i].simbolo, palavraExibir, tabelaPalavras[i].frequencia, tabelaPalavras[i].codigoHuffman); //os %-20 , %-8 é pra dar o espaçamento de 20 caracteres, 8 caracteres, e dps vem o tipo do caractere que vc quer colocar d(int), s(string)
    }
    printf("\n");
}

int main() {
    RegistroPalavra tabelaPalavras[MAX_PALAVRAS];
    int totalPalavras = 0;
    NoArvore *raizHuffman = NULL;

    printf("=== PROGRAMA 2: DECODIFICADOR DE HUFFMAN ===\n\n");

    printf("1. Carregando tabela de registros...\n");
    if (carregarTabelaBinario(tabelaPalavras, &totalPalavras)) {
	    exibirTabela(tabelaPalavras, totalPalavras);

	    printf("2. Reconstruindo arvore de Huffman...\n");
	    raizHuffman = reconstruirArvore(tabelaPalavras, totalPalavras);

	    printf("\n=== ARVORE DE HUFFMAN RECONSTRUIDA (ESTRUTURA) ===\n");
	    exibirArvoreComDirecao(raizHuffman, ' ', tabelaPalavras);

	    printf("\n=== CODIGOS DE HUFFMAN ===\n");
	    exibirCodigos(raizHuffman, tabelaPalavras);

	    printf("\n3. Decodificando arquivo...\n");
	    decodificarArquivo(raizHuffman, tabelaPalavras);

	    printf("=== PROGRAMA FINALIZADO ===\n");
    }

    return 0;
}
