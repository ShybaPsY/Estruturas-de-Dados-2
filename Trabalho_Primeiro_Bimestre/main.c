#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/runtime.h"
#include "src/ui.h"

/* Funcoes auxiliares */
void exibir_ajuda();
void exibir_versao();
int processar_argumentos(int argc, char *argv[], char **nome_arquivo);

int main(int argc, char *argv[]) {
    printf("=== Interpretador JavaScript ===\n");
    printf("Estruturas de Dados II - Prof. Francisco Assis\n\n");
    
    /* Processa argumentos da linha de comando */
    char *nome_arquivo = NULL;
    int resultado_args = processar_argumentos(argc, argv, &nome_arquivo);
    
    if (resultado_args != 1) {
        return resultado_args == 0 ? 0 : 1; /* 0 = sucesso (ajuda/versao), 1 = erro */
    }
    
    /* Inicializa runtime */
    RuntimeInterpretador runtime;
    if (!inicializar_runtime(&runtime)) {
        printf("Erro: Nao foi possivel inicializar o runtime\n");
        return 1;
    }
    
    /* Se foi fornecido arquivo na linha de comando, carrega */
    if (nome_arquivo) {
        printf("Carregando arquivo: %s\n", nome_arquivo);
        
        if (!carregar_programa_runtime(&runtime, nome_arquivo)) {
            printf("Erro: Nao foi possivel carregar o arquivo %s\n", nome_arquivo);
            finalizar_runtime(&runtime);
            return 1;
        }
        
        printf("Arquivo carregado com sucesso!\n");
        printf("Use F8 ou ENTER para executar passo a passo\n");
        printf("Pressione qualquer tecla para continuar...\n");
        getchar();
    }
    
    /* Inicializa interface do usuario */
    EstadoUI ui;
    if (!inicializar_ui(&ui, &runtime)) {
        printf("Erro: Nao foi possivel inicializar a interface\n");
        finalizar_runtime(&runtime);
        return 1;
    }
    
    printf("\n=== Interface Iniciada ===\n");
    printf("Use as teclas de funcao para navegar:\n");
    printf("F7 - Abrir arquivo JavaScript\n");
    printf("F8 - Executar passo (ou ENTER)\n");
    printf("F9 - Visualizar memoria RAM\n");
    printf("F10 - Visualizar console de saida\n");
    printf("ESC - Sair do programa\n\n");
    
    if (!nome_arquivo) {
        printf("Nenhum arquivo carregado. Use F7 para abrir um arquivo .js\n");
    }
    
    printf("Pressione qualquer tecla para iniciar...\n");
    getchar();
    
    /* Executa loop principal */
    int resultado = executar_loop_principal(&ui);
    
    /* Finaliza */
    finalizar_ui(&ui);
    finalizar_runtime(&runtime);
    
    if (resultado) {
        printf("\nInterpretador finalizado com sucesso.\n");
        return 0;
    } else {
        printf("\nErro durante execucao do interpretador.\n");
        return 1;
    }
}

/* Processa argumentos da linha de comando */
int processar_argumentos(int argc, char *argv[], char **nome_arquivo) {
    int i;
    
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            exibir_ajuda();
            return 0; /* Sucesso - exibiu ajuda */
        }
        else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            exibir_versao();
            return 0; /* Sucesso - exibiu versao */
        }
        else if (argv[i][0] == '-') {
            printf("Opcao desconhecida: %s\n", argv[i]);
            printf("Use -h ou --help para ver as opcoes disponiveis.\n");
            return -1; /* Erro */
        }
        else {
            /* Assume que eh um nome de arquivo */
            if (*nome_arquivo == NULL) {
                *nome_arquivo = argv[i];
            } else {
                printf("Multiplos arquivos especificados. Usando apenas: %s\n", *nome_arquivo);
            }
        }
    }
    
    return 1; /* Continua execucao normal */
}

/* Exibe ajuda */
void exibir_ajuda() {
    printf("Uso: interprete [opcoes] [arquivo.js]\n\n");
    printf("Opcoes:\n");
    printf("  -h, --help     Exibe esta ajuda\n");
    printf("  -v, --version  Exibe informacoes de versao\n\n");
    printf("Argumentos:\n");
    printf("  arquivo.js     Arquivo JavaScript para carregar (opcional)\n\n");
    printf("Controles durante a execucao:\n");
    printf("  F7             Abrir arquivo JavaScript\n");
    printf("  F8 / ENTER     Executar proximo passo\n");
    printf("  F9             Visualizar memoria RAM (pilha de variaveis)\n");
    printf("  F10            Visualizar console de saida\n");
    printf("  ESC / Q        Sair do programa\n\n");
    printf("Recursos suportados:\n");
    printf("  - Funcoes com parametros e return\n");
    printf("  - Expressoes aritmeticas (+, -, *, /, %%, **)\n");
    printf("  - Comparacoes (==, !=, >, <, >=, <=)\n");
    printf("  - Operadores logicos (&&, ||, !)\n");
    printf("  - Estruturas de controle (if/else, while, do-while, for)\n");
    printf("  - Arrays com metodos (push, pop, shift, unshift, sort, length)\n");
    printf("  - Funcoes matematicas (Math.sqrt, Math.abs)\n");
    printf("  - Saida formatada (console.log)\n");
    printf("  - Execucao passo a passo com visualizacao da memoria\n\n");
    printf("Exemplo de uso:\n");
    printf("  interprete programa.js\n");
    printf("  interprete --help\n\n");
}

/* Exibe versao */
void exibir_versao() {
    printf("Interpretador JavaScript v1.0\n");
    printf("Implementado em C99 com estruturas de dados classicas\n");
    printf("Desenvolvido para Estruturas de Dados II\n");
    printf("Professor: Francisco Assis da Silva\n\n");
    printf("Recursos:\n");
    printf("  - TAD Lista Generalizada\n");
    printf("  - TAD Pilha para gerenciamento de frames\n");
    printf("  - Tokenizacao completa sem bibliotecas externas\n");
    printf("  - Parser recursivo descendente\n");
    printf("  - Avaliador de expressoes com precedencia\n");
    printf("  - Runtime com controle de fluxo\n");
    printf("  - Interface de stepping interativa\n\n");
    printf("Restricoes seguidas:\n");
    printf("  - C99 padrao (-std=c99 -Wall -Wextra)\n");
    printf("  - Sem const, unsigned, exit(), strtok()\n");
    printf("  - Apenas bibliotecas padrao C\n");
    printf("  - Leitura linha a linha com fgetc + realloc\n");
    printf("  - Nomes de funcoes e variaveis em portugues\n");
    printf("  - Uso exclusivo de listas encadeadas e generalizadas\n\n");
}
