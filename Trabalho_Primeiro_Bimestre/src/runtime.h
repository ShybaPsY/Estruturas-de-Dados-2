#ifndef RUNTIME_H
#define RUNTIME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"
#include "parser.h"
#include "avaliador.h"
#include "pilha.h"

/* Estado do interpretador */
typedef enum {
    ESTADO_PARADO,
    ESTADO_EXECUTANDO,
    ESTADO_PAUSADO,
    ESTADO_FINALIZADO,
    ESTADO_ERRO
} EstadoInterpretador;

/* Estrutura principal do runtime */
typedef struct {
    ProgramaTokenizado programa;
    ContextoExecucao contexto;
    EstadoInterpretador estado;
    
    /* Controle de execucao */
    LinhaCodigo *linha_atual_execucao;
    int numero_linha_atual;
    
    /* Mapeamento de funcoes definidas */
    struct funcao_definida {
        char *nome;
        ListaGen *parametros;
        LinhaCodigo *linha_inicio;
        LinhaCodigo *linha_fim;
        struct funcao_definida *proxima;
    } *funcoes_definidas;
    
    /* Controle de fluxo */
    struct bloco_controle {
        TipoComando tipo;           /* IF, WHILE, FOR, etc */
        LinhaCodigo *linha_inicio;
        LinhaCodigo *linha_fim;
        LinhaCodigo *linha_else;    /* Para comandos IF */
        int condicao_verdadeira;
        struct bloco_controle *anterior;
    } *pilha_blocos;
    
} RuntimeInterpretador;

/* Funcoes principais */
int inicializar_runtime(RuntimeInterpretador *runtime);
int carregar_programa_runtime(RuntimeInterpretador *runtime, char *nome_arquivo);
int executar_passo(RuntimeInterpretador *runtime);
int executar_linha_atual(RuntimeInterpretador *runtime);
void finalizar_runtime(RuntimeInterpretador *runtime);

/* Funcoes de navegacao */
int ir_para_linha(RuntimeInterpretador *runtime, int numero_linha);
int avancar_para_proxima_linha(RuntimeInterpretador *runtime);
LinhaCodigo* obter_linha_atual(RuntimeInterpretador *runtime);

/* Funcoes de controle de fluxo */
int processar_declaracao_funcao(RuntimeInterpretador *runtime, Comando *cmd);
int processar_chamada_funcao(RuntimeInterpretador *runtime, Comando *cmd);
int processar_return(RuntimeInterpretador *runtime, Comando *cmd);
int processar_if(RuntimeInterpretador *runtime, Comando *cmd);
int processar_while(RuntimeInterpretador *runtime, Comando *cmd);
int processar_for(RuntimeInterpretador *runtime, Comando *cmd);

/* Funcoes de blocos */
int empilhar_bloco(RuntimeInterpretador *runtime, TipoComando tipo, LinhaCodigo *inicio);
int desempilhar_bloco(RuntimeInterpretador *runtime);
struct bloco_controle* obter_bloco_atual(RuntimeInterpretador *runtime);

/* Funcoes de funcoes */
int registrar_funcao(RuntimeInterpretador *runtime, char *nome, ListaGen *parametros, 
                     LinhaCodigo *inicio, LinhaCodigo *fim);
struct funcao_definida* buscar_funcao(RuntimeInterpretador *runtime, char *nome);
int chamar_funcao(RuntimeInterpretador *runtime, char *nome, ListaGen *argumentos);

/* Funcoes de estado */
EstadoInterpretador obter_estado(RuntimeInterpretador *runtime);
void definir_estado(RuntimeInterpretador *runtime, EstadoInterpretador estado);

/* Funcoes de debug e informacao */
void imprimir_estado_runtime(RuntimeInterpretador *runtime);
void imprimir_pilha_frames(RuntimeInterpretador *runtime);
int obter_numero_linha_atual(RuntimeInterpretador *runtime);

/* Pre-processamento */
int preprocessar_programa(RuntimeInterpretador *runtime);
int mapear_funcoes(RuntimeInterpretador *runtime);
int mapear_blocos(RuntimeInterpretador *runtime);

#endif
