#ifndef UI_H
#define UI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
    #include <conio.h>  /* Para getch() no Windows */
    #include <windows.h> /* Para SetConsoleCursorPosition */
#endif
#include "runtime.h"

/* Constantes da interface */
#define LARGURA_TELA 80
#define ALTURA_TELA 25
#define LARGURA_FONTE 60
#define ALTURA_FONTE 15
#define LARGURA_MEMORIA 60
#define ALTURA_MEMORIA 15
#define LARGURA_CONSOLE 60
#define ALTURA_CONSOLE 10

/* Modos de exibicao */
typedef enum {
    MODO_FONTE,
    MODO_MEMORIA,
    MODO_CONSOLE
} ModoExibicao;

/* Estado da interface */
typedef struct {
    RuntimeInterpretador *runtime;
    ModoExibicao modo_atual;
    char tela_limpa;
    char mostrar_rodape;
} EstadoUI;

/* Funcoes principais */
int inicializar_ui(EstadoUI *ui, RuntimeInterpretador *runtime);
int executar_loop_principal(EstadoUI *ui);
void finalizar_ui(EstadoUI *ui);

/* Funcoes de comando (teclas de funcao) */
int processar_f7_abrir(EstadoUI *ui);      /* F7 - Abrir arquivo */
int processar_f8_executar(EstadoUI *ui);   /* F8 - Executar passo */
int processar_f9_memoria(EstadoUI *ui);    /* F9 - Mostrar memoria */
int processar_f10_console(EstadoUI *ui);   /* F10 - Mostrar console */

/* Funcoes de renderizacao */
void limpar_tela();
void renderizar_interface(EstadoUI *ui);
void renderizar_fonte(EstadoUI *ui);
void renderizar_memoria(EstadoUI *ui);
void renderizar_console(EstadoUI *ui);
void renderizar_rodape();

/* Funcoes de entrada */
int obter_tecla_pressionada();
int processar_entrada(EstadoUI *ui, int tecla);
char* solicitar_nome_arquivo();

/* Funcoes auxiliares de exibicao */
void desenhar_borda(int x, int y, int largura, int altura, char *titulo);
void posicionar_cursor(int x, int y);
void imprimir_texto_centralizado(int y, char *texto);
void imprimir_linha_destacada(int y, char *texto, int destacar);

/* Funcoes de formatacao */
void formatar_linha_fonte(LinhaCodigo *linha, char *buffer, int tamanho_buffer, 
                         int eh_atual, int eh_executada);
void formatar_pilha_memoria(RuntimeInterpretador *runtime, char buffer[][100], int *num_linhas);
void formatar_console_saida(RuntimeInterpretador *runtime, char buffer[][100], int *num_linhas);

/* Funcoes de navegacao */
int navegar_para_cima(EstadoUI *ui);
int navegar_para_baixo(EstadoUI *ui);

/* Constantes de teclas */
#ifdef _WIN32
    #define TECLA_F7    (65)   /* F7 */
    #define TECLA_F8    (66)   /* F8 */  
    #define TECLA_F9    (67)   /* F9 */
    #define TECLA_F10   (68)   /* F10 */
    #define TECLA_ENTER (13)   /* Enter */
    #define TECLA_ESC   (27)   /* Escape */
    #define TECLA_SETA_CIMA    (72)
    #define TECLA_SETA_BAIXO   (80)
#else
    /* Codigos para sistemas Unix-like */
    #define TECLA_F7    (0x107)
    #define TECLA_F8    (0x108)
    #define TECLA_F9    (0x109)
    #define TECLA_F10   (0x10A)
    #define TECLA_ENTER (10)
    #define TECLA_ESC   (27)
    #define TECLA_SETA_CIMA    (0x103)
    #define TECLA_SETA_BAIXO   (0x102)
#endif

#endif
