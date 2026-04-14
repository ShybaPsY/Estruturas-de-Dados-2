#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

#define MAX_PALAVRAS 1000
#define TAM_PALAVRA 50
#define TAM_CODIGO 50


/** Gabriel Mendes Lopes
 *       ______      __         _      __   __  ___               __             __                         
 *      / ____/___ _/ /_  _____(_)__  / /  /  |/  /__  ____  ____/ /__  _____   / /   ____  ____  ___  _____
 *     / / __/ __ `/ __ \/ ___/ / _ \/ /  / /|_/ / _ \/ __ \/ __  / _ \/ ___/  / /   / __ \/ __ \/ _ \/ ___/
 *    / /_/ / /_/ / /_/ / /  / /  __/ /  / /  / /  __/ / / / /_/ /  __(__  )  / /___/ /_/ / /_/ /  __(__  ) 
 *    \____/\__,_/_.___/_/  /_/\___/_/  /_/  /_/\___/_/ /_/\__,_/\___/____/  /_____/\____/ .___/\___/____/  
 *                                                                                      /_/                 
 */

/** Bryan dos Santos Cruz
 *        ____                                __              _____             __                ______              
 *       / __ )_______  ______ _____     ____/ /___  _____   / ___/____ _____  / /_____  _____   / ____/______  ______
 *      / __  / ___/ / / / __ `/ __ \   / __  / __ \/ ___/   \__ \/ __ `/ __ \/ __/ __ \/ ___/  / /   / ___/ / / /_  /
 *     / /_/ / /  / /_/ / /_/ / / / /  / /_/ / /_/ (__  )   ___/ / /_/ / / / / /_/ /_/ (__  )  / /___/ /  / /_/ / / /_
 *    /_____/_/   \__, /\__,_/_/ /_/   \__,_/\____/____/   /____/\__,_/_/ /_/\__/\____/____/   \____/_/   \__,_/ /___/
 *               /____/                                                                                               
 */



// ESTRUTURAS
typedef struct {
    int simbolo;
    char palavra[TAM_PALAVRA];
    int frequencia;
    char codigoHuffman[TAM_CODIGO];
} RegistroPalavra;

typedef struct NoArvore {
    int simbolo;
    int frequencia;
    struct NoArvore *esq;
    struct NoArvore *dir;
} NoArvore;

typedef struct NoLista {
    NoArvore *noArvore;
    struct NoLista *prox;
} NoLista;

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

// FUNÇÕES
void processarTexto(char texto[], RegistroPalavra tabelaPalavras[], int *totalPalavras);
void adicionarPalavra(char palavra[], RegistroPalavra tabelaPalavras[], int *totalPalavras);
NoArvore* construirArvoreHuffman(RegistroPalavra tabelaPalavras[], int totalPalavras);
void gerarCodigosHuffman(NoArvore *no, char codigo[], int profundidade, RegistroPalavra tabelaPalavras[]);
void exibirTabela(RegistroPalavra tabelaPalavras[], int totalPalavras);
void exibirCodigos(NoArvore *no, RegistroPalavra tabelaPalavras[]);
void exibirArvoreComDirecao(NoArvore *no, char direcao, RegistroPalavra tabelaPalavras[]);
void salvarTabelaBinario(RegistroPalavra tabelaPalavras[], int totalPalavras);
void codificarFrase(char frase[], RegistroPalavra tabelaPalavras[], int totalPalavras);
NoLista* inserirOrdenado(NoLista *lista, NoArvore *no);
NoArvore* criarNo(int simbolo, int freq, NoArvore *esq, NoArvore *dir);
void converterMinuscula(char str[]);
void removerPontuacao(char str[]);

void converterMinuscula(char str[]) {
    int i;
    for (i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void removerPontuacao(char str[]) {
    int i, j;
    j = 0;
    for (i = 0; str[i]; i++) {
        if (str[i] != ',' && str[i] != '.' && str[i] != '!' && str[i] != '?' && str[i] != ';' && str[i] != ':') {
            str[j] = str[i];
            j++;
        }
    }
    str[j] = '\0';
}

void adicionarPalavra(char palavra[], RegistroPalavra tabelaPalavras[], int *totalPalavras) {
    int i, encontrada;
    encontrada = 0;

    for (i = 0; i < *totalPalavras; i++) {
        if (strcmp(tabelaPalavras[i].palavra, palavra) == 0) {
            tabelaPalavras[i].frequencia++;
            encontrada = 1;
            i = *totalPalavras;
        }
    }

    if (encontrada == 0 && *totalPalavras < MAX_PALAVRAS) {
        tabelaPalavras[*totalPalavras].simbolo = *totalPalavras;
        strcpy(tabelaPalavras[*totalPalavras].palavra, palavra);
        tabelaPalavras[*totalPalavras].frequencia = 1;
        tabelaPalavras[*totalPalavras].codigoHuffman[0] = '\0';
        (*totalPalavras)++;
    }
}

void processarTexto(char texto[], RegistroPalavra tabelaPalavras[], int *totalPalavras) {
    char textoCopia[10000];
    char palavraAtual[TAM_PALAVRA];
    int i, j, primeiraPalavra;

    strcpy(textoCopia, texto);
    removerPontuacao(textoCopia);

    i = 0;
    primeiraPalavra = 1;

    while (textoCopia[i] != '\0') {
        j = 0;

        while (textoCopia[i] == ' ') {
            i++;
        }

        while (textoCopia[i] != ' ' && textoCopia[i] != '\0') {
            palavraAtual[j] = textoCopia[i];
            i++;
            j++;
        }
        palavraAtual[j] = '\0';

        if (j > 0) {
            if (primeiraPalavra == 0) {
                adicionarPalavra(" ", tabelaPalavras, &*totalPalavras);
            }
            adicionarPalavra(palavraAtual, tabelaPalavras, &*totalPalavras);
            primeiraPalavra = 0;
        }
    }
}

NoArvore* criarNo(int simbolo, int freq, NoArvore *esq, NoArvore *dir) {
    NoArvore *novo;
    novo = (NoArvore*)malloc(sizeof(NoArvore));
    novo->simbolo = simbolo;
    novo->frequencia = freq;
    novo->esq = esq;
    novo->dir = dir;
    return novo;
}

NoLista* inserirOrdenado(NoLista *lista, NoArvore *no) {
    NoLista *novo;
    NoLista *atual;

    novo = (NoLista*)malloc(sizeof(NoLista));
    novo->noArvore = no;
    novo->prox = NULL;

    if (lista == NULL || no->frequencia < lista->noArvore->frequencia) {
        novo->prox = lista;
        return novo;
    }

    atual = lista;
    while (atual->prox != NULL && atual->prox->noArvore->frequencia <= no->frequencia) {
        atual = atual->prox;
    }

    novo->prox = atual->prox;
    atual->prox = novo;

    return lista;
}

NoArvore* construirArvoreHuffman(RegistroPalavra tabelaPalavras[], int totalPalavras) {
    NoLista *lista;
    NoLista *primeiro;
    NoLista *segundo;
    NoArvore *no;
    NoArvore *novo;
    NoArvore *raiz;
    int i;

    lista = NULL;
    raiz = NULL;

    for (i = 0; i < totalPalavras; i++) {
        no = criarNo(tabelaPalavras[i].simbolo, tabelaPalavras[i].frequencia, NULL, NULL);
        lista = inserirOrdenado(lista, no);
    }

    while (lista != NULL && lista->prox != NULL) {
        primeiro = lista;
        segundo = lista->prox;
        lista = lista->prox->prox;

        novo = criarNo(-1, primeiro->noArvore->frequencia + segundo->noArvore->frequencia, primeiro->noArvore, segundo->noArvore);

        free(primeiro);
        free(segundo);

        lista = inserirOrdenado(lista, novo);
    }

    if (lista != NULL) {
        raiz = lista->noArvore;
        free(lista);
    }

    return raiz;
}

void gerarCodigosHuffman(NoArvore *no, char codigo[], int profundidade, RegistroPalavra tabelaPalavras[]) {
    if (no != NULL) {
	    if (no->esq == NULL && no->dir == NULL) {
	        codigo[profundidade] = '\0';
	        strcpy(tabelaPalavras[no->simbolo].codigoHuffman, codigo);
	    }
	
	    if (no->esq) {
	        codigo[profundidade] = '0';
	        gerarCodigosHuffman(no->esq, codigo, profundidade + 1, tabelaPalavras);
	    }
	
	    if (no->dir) {
	        codigo[profundidade] = '1';
	        gerarCodigosHuffman(no->dir, codigo, profundidade + 1, tabelaPalavras);
	    }
	}
}

void exibirCodigos(NoArvore *no, RegistroPalavra tabelaPalavras[]) { // aqui eu fiz igual ta no livro do silvio lago só com algumas adaptações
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
	        printf("(<,%d)\n", no->frequencia);  // simbolo < pra significar que tem 2 filhos
	    }
	    else{
	        char palavraExibir[25];
	        if (strcmp(tabelaPalavras[no->simbolo].palavra, " ") == 0) {
	            strcpy(palavraExibir, "[ESP]");
	        }
			else {
	            strcpy(palavraExibir, tabelaPalavras[no->simbolo].palavra);
	        }
	        printf("(%s,%d)\n", palavraExibir, no->frequencia);
	    }
	
	    exibirArvoreComDirecao(no->esq, '\\', tabelaPalavras);  // pra ir pra esquerda, como não da pra colocar só um \ por que é comando, tem que colocar \\ ou 92
	    n--;
	}
}


void exibirTabela(RegistroPalavra tabelaPalavras[], int totalPalavras) {
    int i;
    char palavraExibir[25];

    printf("\n=== TABELA DE PALAVRAS ===\n");
    printf("%-8s %-20s %-12s %-20s\n", "Simbolo", "Palavra", "Frequencia", "Codigo"); //os %-20 , %-8 é pra dar o espaçamento de 20 caracteres, 8 caracteres, e dps vem o tipo do caractere que vc quer colocar d(int), s(string)
    printf("----------------------------------------------------------------\n");

    for (i = 0; i < totalPalavras; i++) {
        if (strcmp(tabelaPalavras[i].palavra, " ") == 0) {
            strcpy(palavraExibir, "[ESPACO]");
        }
		else {
            strcpy(palavraExibir, tabelaPalavras[i].palavra);
        }

        printf("%-8d %-20s %-12d %-20s\n", tabelaPalavras[i].simbolo, palavraExibir, tabelaPalavras[i].frequencia, tabelaPalavras[i].codigoHuffman); //os %-20 , %-8 é pra dar o espaçamento de 20 caracteres, 8 caracteres, e dps vem o tipo do caractere que vc quer colocar d(int), s(string)
    }
    printf("\n");
}

void salvarTabelaBinario(RegistroPalavra tabelaPalavras[], int totalPalavras) {
    FILE *arquivo;

    arquivo = fopen("registros.bin", "wb");
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo de registros!\n");
    }
    else{
    	fwrite(&totalPalavras, sizeof(int), 1, arquivo);
	    fwrite(tabelaPalavras, sizeof(RegistroPalavra), totalPalavras, arquivo);

	    fclose(arquivo);
	    printf("Tabela salva em 'registros.bin'\n");
    }
}

void codificarFrase(char frase[], RegistroPalavra tabelaPalavras[], int totalPalavras) {
    char fraseCopia[10000];
    char palavraAtual[TAM_PALAVRA];
    char bitsTotais[50000];
    ByteBits byteAtual;
    FILE *arquivo;
    int i, j, primeiraPalavra, encontrada, numBits, k;

    strcpy(fraseCopia, frase);
    removerPontuacao(fraseCopia);

    bitsTotais[0] = '\0';
    i = 0;
    primeiraPalavra = 1;

    while (fraseCopia[i] != '\0') {
        j = 0;

        while (fraseCopia[i] == ' ') {
            i++;
        }

        while (fraseCopia[i] != ' ' && fraseCopia[i] != '\0') {
            palavraAtual[j] = fraseCopia[i];
            i++;
            j++;
        }
        palavraAtual[j] = '\0';

        if (j > 0) {
            if (primeiraPalavra == 0) {
                for (k = 0; k < totalPalavras; k++) {
                    if (strcmp(tabelaPalavras[k].palavra, " ") == 0) {
                        strcat(bitsTotais, tabelaPalavras[k].codigoHuffman);
                        k = totalPalavras; // tinha feito o teste de mesa, e esse era o jeito otimizado de fazer esse for kkkkk, se eu coloco a condição do IF no for, teria que ter o if ainda pra saber quando dar o strcat()
                    }
                }
            }
            primeiraPalavra = 0;

            encontrada = 0;
            for (k = 0; k < totalPalavras; k++) {
                if (strcmp(tabelaPalavras[k].palavra, palavraAtual) == 0) {
                    strcat(bitsTotais, tabelaPalavras[k].codigoHuffman); 
                    encontrada = 1;
                    k = totalPalavras; //mesma coisa aqui
                }
            }

            if (encontrada == 0) {
                printf("AVISO: Palavra '%s' nao encontrada na tabela!\n", palavraAtual);
            }
        }
    }

    printf("\n=== CODIFICACAO ===\n");
    printf("Frase original: %s\n", frase);
    printf("Sequencia de bits (%d bits): %s\n", strlen(bitsTotais), bitsTotais);

    arquivo = fopen("codificado.bin", "wb");
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo codificado!\n");
    }
	else{
		numBits = strlen(bitsTotais);
	    fwrite(&numBits, sizeof(int), 1, arquivo);
	
	    for (i = 0; i < numBits; i += 8) {
	        byteAtual.byte = 0;

	        for (j = 0; j < 8 && (i + j) < numBits; j++) {
	            if (bitsTotais[i + j] == '1') {
	                if (j == 0) byteAtual.bits.b7 = 1;
	                else if (j == 1) byteAtual.bits.b6 = 1;
	                else if (j == 2) byteAtual.bits.b5 = 1;
	                else if (j == 3) byteAtual.bits.b4 = 1;
	                else if (j == 4) byteAtual.bits.b3 = 1;
	                else if (j == 5) byteAtual.bits.b2 = 1;
	                else if (j == 6) byteAtual.bits.b1 = 1;
	                else if (j == 7) byteAtual.bits.b0 = 1;
	            }
	        }

	        fwrite(&byteAtual.byte, sizeof(unsigned char), 1, arquivo);
	    }
	
	    fclose(arquivo);
	    printf("Frase codificada salva em 'codificado.bin' (%d bytes)\n", (numBits + 7) / 8 + sizeof(int));	
	}
}

int main() {
    char textoTreino[10000] = "Amar é sonhar, sonhar é viver, viver é curtir, curtir é amar. Cada um terá uma escolha, cada um fará a escolha, cada um escolhe a sua escolha. Levaremos um tempo para crescer, levaremos um tempo para amadurecer, levaremos um tempo para entender, levaremos um tempo para envelhecer, levaremos um tempo para morrer.";
	char fraseCodificar[1000] = "Cada um terá um tempo para entender a sua escolha.";

    char codigoTemp[TAM_CODIGO];
    RegistroPalavra tabelaPalavras[MAX_PALAVRAS];
    int totalPalavras = 0;
    NoArvore *raizHuffman = NULL;

	setlocale(LC_ALL, "Portuguese"); // cmd poder ler portugues

    printf("=== PROGRAMA 1: CODIFICADOR DE HUFFMAN ===\n\n");

    printf("1. Processando texto e contando frequencias...\n");
    processarTexto(textoTreino, tabelaPalavras, &totalPalavras);
    printf("Total de palavras unicas: %d\n", totalPalavras);

    printf("\n2. Construindo arvore de Huffman...\n");
    raizHuffman = construirArvoreHuffman(tabelaPalavras, totalPalavras);
    printf("Arvore construida!\n");

    printf("\n3. Gerando codigos de Huffman...\n");
    gerarCodigosHuffman(raizHuffman, codigoTemp, 0, tabelaPalavras);
    printf("Codigos gerados!\n");

    exibirTabela(tabelaPalavras, totalPalavras);

    printf("\n=== ARVORE DE HUFFMAN (ESTRUTURA) ===\n");
    exibirArvoreComDirecao(raizHuffman, ' ', tabelaPalavras);

    printf("\n=== CODIGOS DE HUFFMAN ===\n");
    exibirCodigos(raizHuffman, tabelaPalavras);

    printf("\n4. Salvando tabela em arquivo binario...\n");
    salvarTabelaBinario(tabelaPalavras, totalPalavras);

    printf("\n5. Codificando frase...\n");
    codificarFrase(fraseCodificar, tabelaPalavras, totalPalavras);

    printf("\n=== PROGRAMA FINALIZADO ===\n");

    return 0;
}
