// EXECUCAO DOS COMANDOS
//cada comando le os seus tokens e so faz alguma coisa se executa for 1
//com executa em 0 ele e pulado, serve para o if que nao entrou e para o fim do while

void passo(Estado *e, char sempre);
void executaComando(Estado *e, char executa);

typedef struct{
	Linha *linha;
	Token *token;
} Posicao;

Posicao guardarPosicao(Estado *e){
	Posicao p;
	
	p.linha = e->linha;
	p.token = e->token;
	return p;
}

void voltarPosicao(Estado *e, Posicao p){
	e->linha = p.linha;
	e->token = p.token;
}

char podeExecutar(Estado *e){
	return !e->desvio && !parou(e);
}

// FUNCOES

//fica no nome da funcao, devolve 0 se ela nao existe
char buscaFuncao(Estado *e, char nome[]){
	Linha *linha;
	Token *token;
	
	for(linha=e->pPrograma; linha!=NULL; linha=linha->prox){
		for(token=linha->pTokens; token!=NULL; token=token->prox){
			if(strcmp(token->token, "function")==0 && token->prox!=NULL && strcmp(token->prox->token, nome)==0){
				e->linha = linha;
				e->token = token->prox;
				return 1;
			}
		}
	}
	return 0;
}

void consoleLog(Estado *e, ListaGen *param){
	while(param!=NULL){
		escreverValor(e, param, 0, 0);
		param = param->cauda;
		if(param!=NULL)
			escrever(e, " ", 0);
	}
	escrever(e, "", 1);
}

void consoleTable(Estado *e, ListaGen *param){
	ListaGen *aux;
	char texto[30];
	int i;
	
	if(param==NULL || param->terminal!='A')
		consoleLog(e, param);
	else{
		escrever(e, "(index)  Values", 1);
		i = 0;
		for(aux=param->no.vetor->inicio; aux!=NULL; aux=aux->cauda){
			sprintf(texto, "%-7d  ", i);
			escrever(e, texto, 0);
			escreverValor(e, aux, 1, 0);
			escrever(e, "", 1);
			i++;
		}
	}
}

//empilha o endereco de quem chamou e os parametros, executa o corpo e desempilha tudo
//no->cabeca sao os parametros ja resolvidos, o valor do return fica no proprio no
void chamaFuncao(Estado *e, ListaGen *no){
	Posicao volta;
	Linha *linhaParada;
	ListaGen *param, *valor;
	char nome[TAM_TEXTO];
	int nivel;
	
	strcpy(nome, no->no.texto);
	param = no->cabeca;
	indefinido(no);
	
	if(strcmp(nome, "console.log") == 0)
		consoleLog(e, param);
	else{
		if(strcmp(nome, "console.table") == 0)
			consoleTable(e, param);
		else{
			volta = guardarPosicao(e);
			if(strcmp(nome, "parseInt")==0 && param!=NULL){
				nome[0] = '\0';
				paraTexto(e, param, nome);
				mudaNumero(no, inteiroTexto(nome));
			}
			else{
				if(e->chamadas >= MAX_CHAMADAS)
					marcarErro(e, "Muitas chamadas de funcao, a pilha encheu:", nome);
				else{
					if(!buscaFuncao(e, nome))
						marcarErro(e, "Funcao nao existe:", nome);
					else{
						nivel = e->nivel;
						linhaParada = e->linhaParada;
						e->linhaParada = NULL;
						e->chamadas++;
						e->nivel++;
						push(e, "[endereco]", NULL, volta.linha);
						
						avancar(e);
						exigir(e, "(");
						while(!parou(e) && !ehToken(e, ")")){
							valor = criaNodo('U');
							indefinido(valor);
							if(param!=NULL){
								copiaValor(valor, param);
								param = param->cauda;
							}
							if(tokenNome(e))
								push(e, e->token->token, valor, NULL);
							else{
								marcarErro(e, "Parametro invalido na funcao", nome);
								destroi(&valor);
							}
							avancar(e);
							if(!ehToken(e, ")"))
								exigir(e, ",");
						}
						exigir(e, ")");
						if(!ehToken(e, "{"))
							marcarErro(e, "Faltou o {", "");
						if(!parou(e))
							executaComando(e, 1);
						
						if(e->desvio=='R' && e->retorno!=NULL)
							copiaValor(no, e->retorno);
						destroi(&e->retorno);
						e->desvio = 0;
						popNivel(e, nivel);
						e->chamadas--;
						e->linhaParada = linhaParada;
						voltarPosicao(e, volta);
					}
				}
			}
		}
	}
}

// COMANDOS SIMPLES

void declarar(Estado *e, char executa){
	ListaGen *valor;
	Memoria *aux;
	char nome[TAM_NOME], constante, continua;
	
	constante = ehToken(e, "const");
	avancar(e);
	do{
		if(!tokenNome(e)){
			marcarErro(e, "Faltou o nome da variavel", "");
			continua = 0;
		}
		else{
			strcpy(nome, e->token->token);
			avancar(e);
			valor = NULL;
			if(ehToken(e, "=")){
				avancar(e);
				valor = constroi(e);
				if(executa && !parou(e))
					podaLista(e, valor);
			}
			else{
				valor = criaNodo('U');
				indefinido(valor);
			}
			
			if(executa && !parou(e)){
				aux = e->memoria;
				while(aux!=NULL && aux->valor!=NULL && aux->nivel==e->nivel && strcmp(aux->identificador, nome)!=0){
					aux = aux->prox;
				}
				if(aux!=NULL && aux->valor!=NULL && aux->nivel==e->nivel)
					marcarErro(e, "Variavel ja foi declarada:", nome);
			}
			if(executa && !parou(e)){
				push(e, nome, valor, NULL);
				e->memoria->constante = constante;
			}
			else
				destroi(&valor);
			
			continua = ehToken(e, ",");
			if(continua)
				avancar(e);
		}
	}while(continua && !parou(e));
}

void retornar(Estado *e, char executa){
	ListaGen *valor;
	Linha *linha;
	
	linha = e->linha;
	avancar(e);
	valor = NULL;
	if(e->token!=NULL && e->linha==linha && !ehToken(e, ";") && !ehToken(e, "}") && !ehToken(e, "fim-func")){
		valor = constroi(e);
		if(executa && !parou(e))
			podaLista(e, valor);
	}
	if(executa && !parou(e)){
		if(e->chamadas == 0)
			marcarErro(e, "return fora de funcao", "");
		destroi(&e->retorno);
		e->retorno = valor;
		e->desvio = 'R';
	}
	else
		destroi(&valor);
}

//atribuicao, i++ ou chamada de funcao
void executaExpressao(Estado *e, char executa){
	ListaGen *alvo, *valor, *destino;
	char operador[3];
	
	alvo = constroi(e);
	if(ehToken(e, "=") || ehToken(e, "+=") || ehToken(e, "-=") || ehToken(e, "*=") || ehToken(e, "/=") || ehToken(e, "%=")){
		strcpy(operador, e->token->token);
		avancar(e);
		valor = constroi(e);
		if(alvo->cauda!=NULL || (alvo->terminal!='I' && alvo->terminal!='['))
			marcarErro(e, "Nao da para mudar o valor disso", "");
		if(executa && !parou(e)){
			podaLista(e, valor);
			if(!parou(e)){
				destino = enderecoValor(e, alvo);
				if(!parou(e)){
					if(destino!=NULL){
						if(strcmp(operador, "=") == 0)
							copiaValor(destino, valor);
						else{
							operador[1] = '\0';
							calcula(e, destino, operador, valor);
						}
					}
					else{
						if(strcmp(operador, "=") == 0){
							inserirGlobal(e, alvo->no.texto, valor);
							valor = NULL;
						}
						else
							marcarErro(e, "Variavel nao existe:", alvo->no.texto);
					}
				}
			}
		}
		destroi(&valor);
	}
	else{
		if(executa && !parou(e))
			podaLista(e, alvo);
	}
	destroi(&alvo);
}

void executaSimples(Estado *e, char executa){
	if(ehToken(e, "let") || ehToken(e, "const") || ehToken(e, "var"))
		declarar(e, executa);
	else{
		if(ehToken(e, "return"))
			retornar(e, executa);
		else{
			if(ehToken(e, "break") || ehToken(e, "continue")){
				if(executa)
					e->desvio = toupper(e->token->token[0]);
				avancar(e);
			}
			else
				executaExpressao(e, executa);
		}
	}
}

// ESTRUTURAS DE CONTROLE

//le a condicao entre parenteses e devolve se e verdadeira
char lerCondicao(Estado *e, char executa){
	ListaGen *cond;
	char valor = 0;
	
	exigir(e, "(");
	if(!parou(e)){
		cond = constroi(e);
		if(executa && !parou(e)){
			podaLista(e, cond);
			valor = !parou(e) && verdadeiro(cond);
		}
		destroi(&cond);
		exigir(e, ")");
	}
	return valor && !parou(e);
}

//devolve 1 se a repeticao tem que parar, o continue so cancela o resto do bloco
char trataDesvio(Estado *e){
	char parar;
	
	parar = e->desvio=='B' || e->desvio=='R' || parou(e);
	if(e->desvio=='B' || e->desvio=='C')
		e->desvio = 0;
	return parar;
}

void executaIf(Estado *e, char executa){
	char valor;
	
	if(executa)
		passo(e, 1);
	avancar(e);
	valor = lerCondicao(e, executa);
	executaComando(e, valor);
	if(!parou(e) && ehToken(e, "else")){
		avancar(e);
		executaComando(e, executa && !valor && podeExecutar(e));
	}
}

void executaWhile(Estado *e, char executa){
	Posicao inicio;
	char valor, parar;
	
	inicio = guardarPosicao(e);
	do{
		voltarPosicao(e, inicio);
		if(executa)
			passo(e, 1);
		avancar(e);
		valor = lerCondicao(e, executa);
		executaComando(e, valor);
		parar = valor && trataDesvio(e);
	}while(valor && !parar && !parou(e));
}

void executaDoWhile(Estado *e, char executa){
	Posicao inicio;
	char valor, parar;
	
	avancar(e);
	inicio = guardarPosicao(e);
	do{
		voltarPosicao(e, inicio);
		executaComando(e, executa);
		parar = executa && trataDesvio(e);
		if(executa && !parar)
			passo(e, 1);
		exigir(e, "while");
		valor = lerCondicao(e, executa && !parar);
	}while(valor && !parou(e));
	if(ehToken(e, ";"))
		avancar(e);
}

void executaFor(Estado *e, char executa){
	Posicao cabecalho, condicao, incremento, fim;
	ListaGen *cond;
	char valor, parar;
	int nivel;
	
	nivel = e->nivel;
	cabecalho = guardarPosicao(e);
	if(executa){
		passo(e, 1);
		e->nivel++;
	}
	avancar(e);
	exigir(e, "(");
	if(!parou(e) && !ehToken(e, ";"))
		executaSimples(e, executa);
	exigir(e, ";");
	condicao = guardarPosicao(e);
	fim = condicao;
	do{
		voltarPosicao(e, condicao);
		valor = executa;
		if(!parou(e) && !ehToken(e, ";")){
			cond = constroi(e);
			if(executa && !parou(e)){
				podaLista(e, cond);
				valor = verdadeiro(cond);
			}
			destroi(&cond);
		}
		exigir(e, ";");
		incremento = guardarPosicao(e);
		if(!parou(e) && !ehToken(e, ")"))
			executaSimples(e, 0);
		exigir(e, ")");
		
		valor = valor && !parou(e);
		if(!parou(e))
			executaComando(e, valor);
		parar = valor && trataDesvio(e);
		fim = guardarPosicao(e);
		
		if(valor && !parar && !parou(e)){
			//volta para o cabecalho e faz o incremento
			voltarPosicao(e, cabecalho);
			passo(e, 1);
			voltarPosicao(e, incremento);
			if(!ehToken(e, ")"))
				executaSimples(e, podeExecutar(e));
		}
	}while(valor && !parar && !parou(e));
	if(!parou(e))
		voltarPosicao(e, fim);
	if(executa)
		popNivel(e, nivel);
}

void executaBloco(Estado *e, char executa){
	int nivel;
	
	nivel = e->nivel;
	if(executa)
		e->nivel++;
	avancar(e);
	while(!parou(e) && e->token!=NULL && !ehToken(e, "}") && !ehToken(e, "fim-func")){
		executaComando(e, executa && podeExecutar(e));
	}
	if(!parou(e)){
		if(e->token == NULL)
			marcarErro(e, "Faltou o", "}");
		else
			avancar(e);
	}
	if(executa)
		popNivel(e, nivel);
}

//a funcao so e executada quando alguem chama
void pulaFuncao(Estado *e){
	int abertas = 0;
	
	do{
		if(ehToken(e, "function"))
			abertas++;
		if(ehToken(e, "fim-func"))
			abertas--;
		avancar(e);
	}while(abertas>0 && e->token!=NULL);
}

void executaComando(Estado *e, char executa){
	if(!parou(e) && e->token!=NULL){
		if(ehToken(e, "{"))
			executaBloco(e, executa);
		else{
			if(ehToken(e, "function"))
				pulaFuncao(e);
			else{
				if(ehToken(e, "if"))
					executaIf(e, executa);
				else{
					if(ehToken(e, "while"))
						executaWhile(e, executa);
					else{
						if(ehToken(e, "do"))
							executaDoWhile(e, executa);
						else{
							if(ehToken(e, "for"))
								executaFor(e, executa);
							else{
								if(ehToken(e, ";"))
									avancar(e);
								else{
									if(executa)
										passo(e, 0);
									if(!parou(e)){
										executaSimples(e, executa);
										if(ehToken(e, ";"))
											avancar(e);
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

void executaPrograma(Estado *e){
	limparExecucao(e);
	e->linha = e->pPrograma;
	if(e->linha!=NULL){
		e->token = e->linha->pTokens;
		if(e->token == NULL)
			avancar(e);
	}
	while(!parou(e) && e->token!=NULL){
		executaComando(e, podeExecutar(e));
	}
	e->ultimaLinha = e->linhaParada;
	e->linhaParada = NULL;
}
