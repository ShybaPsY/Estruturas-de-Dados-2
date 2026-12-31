// EXPRESSOES: tokens -> lista generalizada -> poda ate sobrar um nodo com o valor

ListaGen *constroi(Estado *e);
void podaLista(Estado *e, ListaGen *l);
void chamaFuncao(Estado *e, ListaGen *no);

// TOKEN ATUAL

//anda um token, se acabou a linha vai para a proxima que tiver alguma coisa
void avancar(Estado *e){
	if(e->token!=NULL)
		e->token = e->token->prox;
	while(e->token==NULL && e->linha!=NULL){
		e->linha = e->linha->prox;
		if(e->linha!=NULL)
			e->token = e->linha->pTokens;
	}
}

char ehToken(Estado *e, char texto[]){
	return e->token!=NULL && strcmp(e->token->token, texto)==0;
}

void exigir(Estado *e, char texto[]){
	if(ehToken(e, texto))
		avancar(e);
	else
		marcarErro(e, "Faltou o", texto);
}

char ehReservada(char texto[]){
	return strcmp(texto, "let")==0 || strcmp(texto, "const")==0 || strcmp(texto, "var")==0 ||
		strcmp(texto, "if")==0 || strcmp(texto, "else")==0 || strcmp(texto, "while")==0 ||
		strcmp(texto, "do")==0 || strcmp(texto, "for")==0 || strcmp(texto, "return")==0 ||
		strcmp(texto, "function")==0 || strcmp(texto, "fim-func")==0 || strcmp(texto, "break")==0 ||
		strcmp(texto, "continue")==0;
}

char tokenNome(Estado *e){
	return e->token!=NULL && !isdigit((unsigned char)e->token->token[0]) &&
		ehNome(e->token->token[0]) && !ehReservada(e->token->token);
}

//ordem em que os operadores sao resolvidos, 0 se nao e operador
int prioridade(char operador[]){
	if(strcmp(operador, "**") == 0)
		return 1;
	if(strcmp(operador, "*")==0 || strcmp(operador, "/")==0 || strcmp(operador, "%")==0)
		return 2;
	if(strcmp(operador, "+")==0 || strcmp(operador, "-")==0)
		return 3;
	if(strcmp(operador, "<")==0 || strcmp(operador, ">")==0 || strcmp(operador, "<=")==0 || strcmp(operador, ">=")==0)
		return 4;
	if(strcmp(operador, "==")==0 || strcmp(operador, "!=")==0)
		return 5;
	if(strcmp(operador, "&&") == 0)
		return 6;
	if(strcmp(operador, "||") == 0)
		return 7;
	return 0;
}

// CONSTRUCAO DA LISTA

//expressoes separadas por virgula, cada uma vira um nodo P
ListaGen *lerParametros(Estado *e, char fecha[]){
	ListaGen *inicio, *fim, *nova;
	
	inicio = fim = NULL;
	while(!parou(e) && e->token!=NULL && !ehToken(e, fecha)){
		nova = criaNodo('P');
		nova->cabeca = constroi(e);
		if(inicio == NULL)
			inicio = nova;
		else
			fim->cauda = nova;
		fim = nova;
		if(!ehToken(e, fecha))
			exigir(e, ",");
	}
	exigir(e, fecha);
	return inicio;
}

ListaGen *lerNome(Estado *e){
	ListaGen *nova;
	char nome[TAM_NOME];
	
	strcpy(nome, e->token->token);
	avancar(e);
	if(strcmp(nome, "true")==0 || strcmp(nome, "false")==0)
		nova = criaValor('B', strcmp(nome, "true")==0);
	else{
		if(strcmp(nome, "undefined")==0 || strcmp(nome, "null")==0){
			nova = criaNodo('U');
			strcpy(nova->no.texto, nome);
		}
		else{
			nova = criaNodo('I');
			strcpy(nova->no.texto, nome);
			
			if((strcmp(nome, "console")==0 || strcmp(nome, "Math")==0) && ehToken(e, ".")){
				avancar(e);
				if(e->token!=NULL){
					if(strcmp(nome, "Math") == 0){
						nova->terminal = 'F';
						sprintf(nova->no.texto, "%.49s", e->token->token);
						if(!ehToken(e, "sqrt") && !ehToken(e, "abs"))
							marcarErro(e, "Funcao matematica nao suportada:", e->token->token);
					}
					else{
						nova->terminal = 'C';
						sprintf(nova->no.texto, "console.%.49s", e->token->token);
						if(!ehToken(e, "log") && !ehToken(e, "table"))
							marcarErro(e, "Comando nao suportado:", nova->no.texto);
					}
				}
				avancar(e);
				exigir(e, "(");
				nova->cabeca = lerParametros(e, ")");
			}
			else{
				if(ehToken(e, "(")){
					nova->terminal = 'C';
					avancar(e);
					nova->cabeca = lerParametros(e, ")");
				}
			}
		}
	}
	return nova;
}

//o que vem depois do valor: [posicao], .metodo() e ++
//cada um vira um nodo novo com o valor na cabeca
ListaGen *lerComplementos(Estado *e, ListaGen *valor){
	ListaGen *nova;
	
	while(!parou(e) && (ehToken(e, "[") || ehToken(e, "."))){
		if(ehToken(e, "[")){
			nova = criaNodo('[');
			avancar(e);
			nova->cabeca = valor;
			valor->cauda = criaNodo('P');
			valor->cauda->cabeca = constroi(e);
			exigir(e, "]");
		}
		else{
			nova = criaNodo('.');
			avancar(e);
			nova->cabeca = valor;
			if(!tokenNome(e))
				marcarErro(e, "Faltou o nome depois do ponto", "");
			else{
				strcpy(nova->no.texto, e->token->token);
				avancar(e);
				if(strcmp(nova->no.texto, "length") != 0){
					exigir(e, "(");
					valor->cauda = lerParametros(e, ")");
				}
			}
		}
		valor = nova;
	}
	
	if(!parou(e) && (ehToken(e, "++") || ehToken(e, "--"))){
		nova = criaNodo('+');
		strcpy(nova->no.operador, e->token->token);
		avancar(e);
		nova->cabeca = valor;
		valor = nova;
	}
	return valor;
}

ListaGen *lerValor(Estado *e){
	ListaGen *nova;
	char c;
	
	if(e->token == NULL){
		marcarErro(e, "Expressao incompleta", "");
		return criaNodo('U');
	}
	
	c = e->token->token[0];
	if(ehToken(e, "!") || ehToken(e, "-") || ehToken(e, "+")){
		//!x e -x viram parenteses com o operador e o valor
		nova = criaNodo('P');
		nova->cabeca = criaNodo('O');
		strcpy(nova->cabeca->no.operador, e->token->token);
		avancar(e);
		nova->cabeca->cauda = lerValor(e);
		return nova;
	}
	if(ehToken(e, "++") || ehToken(e, "--")){
		nova = criaNodo('p');
		strcpy(nova->no.operador, e->token->token);
		avancar(e);
		nova->cabeca = lerValor(e);
		return nova;
	}
	
	if(isdigit((unsigned char)c) || (c=='.' && isdigit((unsigned char)e->token->token[1]))){
		nova = criaValor('V', atof(e->token->token));
		avancar(e);
	}
	else{
		if(c == '"'){
			nova = criaNodo('S');
			strcpy(nova->no.texto, e->token->token+1);
			avancar(e);
		}
		else{
			if(ehToken(e, "(")){
				nova = criaNodo('P');
				avancar(e);
				nova->cabeca = constroi(e);
				exigir(e, ")");
			}
			else{
				if(ehToken(e, "[")){
					nova = criaNodo('L');
					avancar(e);
					nova->cabeca = lerParametros(e, "]");
				}
				else{
					if(tokenNome(e))
						nova = lerNome(e);
					else{
						marcarErro(e, "Esperava um valor e veio", e->token->token);
						nova = criaNodo('U');
					}
				}
			}
		}
	}
	return lerComplementos(e, nova);
}

//valor operador valor operador valor...
ListaGen *constroi(Estado *e){
	ListaGen *inicio, *fim;
	
	inicio = lerValor(e);
	fim = inicio;
	while(!parou(e) && e->token!=NULL && prioridade(e->token->token)>0){
		fim->cauda = criaNodo('O');
		fim = fim->cauda;
		strcpy(fim->no.operador, e->token->token);
		avancar(e);
		fim->cauda = lerValor(e);
		fim = fim->cauda;
	}
	return inicio;
}

// CONVERSOES

//escreve o numero igual ao JavaScript, com o minimo de casas que nao perde valor
void numeroTexto(double valor, char texto[]){
	char num[40];
	int digitos, expoente, casas, i, pos;
	
	if(isnan(valor))
		strcpy(texto, "NaN");
	else{
		if(isinf(valor)){
			if(valor > 0)
				strcpy(texto, "Infinity");
			else
				strcpy(texto, "-Infinity");
		}
		else{
			if(valor == 0)
				strcpy(texto, "0");
			else{
				digitos = 0;
				do{
					sprintf(num, "%.*e", digitos, valor);
					digitos++;
				}while(digitos<17 && atof(num)!=valor);
				expoente = atoi(strchr(num, 'e')+1);
				if(expoente>=-6 && expoente<21){
					casas = digitos-1-expoente;
					if(casas >= 0)
						sprintf(texto, "%.*f", casas, valor);
					else{
						//numero grande, depois dos digitos so tem zeros
						*strchr(num, 'e') = '\0';
						i = 0;
						for(pos=0; num[pos]!='\0'; pos++){
							if(num[pos] != '.'){
								texto[i] = num[pos];
								i++;
							}
						}
						while(casas < 0){
							texto[i] = '0';
							i++;
							casas++;
						}
						texto[i] = '\0';
					}
				}
				else{
					*strchr(num, 'e') = '\0';
					sprintf(texto, "%se%+d", num, expoente);
				}
			}
		}
	}
}

//parseInt: pega os digitos do comeco e ignora o resto
double inteiroTexto(char texto[]){
	double valor;
	int i, sinal;
	
	i = 0;
	sinal = 1;
	while(isspace((unsigned char)texto[i])){
		i++;
	}
	if(texto[i]=='-' || texto[i]=='+'){
		if(texto[i] == '-')
			sinal = -1;
		i++;
	}
	if(!isdigit((unsigned char)texto[i]))
		return NAN;
	valor = 0;
	while(isdigit((unsigned char)texto[i])){
		valor = valor*10 + (texto[i]-'0');
		i++;
	}
	return sinal*valor;
}

double paraNumero(ListaGen *no){
	char *resto;
	double valor;
	
	switch(no->terminal){
		case 'V':
		case 'B':
			return no->no.valor;
		case 'S':
			valor = strtod(no->no.texto, &resto);
			while(isspace((unsigned char)*resto)){
				resto++;
			}
			if(*resto == '\0')
				return valor;
			break;
		case 'U':
			if(strcmp(no->no.texto, "null") == 0)
				return 0;
			break;
	}
	return NAN;
}

void juntar(Estado *e, char destino[], char texto[]){
	if(strlen(destino)+strlen(texto) >= TAM_TEXTO)
		marcarErro(e, "Texto muito grande", "");
	else
		strcat(destino, texto);
}

//acrescenta o valor no fim do texto, o array sai com os elementos separados por virgula
void paraTexto(Estado *e, ListaGen *no, char texto[]){
	char num[60];
	ListaGen *aux;
	
	switch(no->terminal){
		case 'V':
			numeroTexto(no->no.valor, num);
			juntar(e, texto, num);
			break;
		case 'S':
			juntar(e, texto, no->no.texto);
			break;
		case 'B':
			if(no->no.valor)
				juntar(e, texto, "true");
			else
				juntar(e, texto, "false");
			break;
		case 'U':
			juntar(e, texto, no->no.texto);
			break;
		case 'A':
			aux = no->no.vetor->inicio;
			while(aux!=NULL){
				if(aux->terminal != 'U')
					paraTexto(e, aux, texto);
				aux = aux->cauda;
				if(aux!=NULL)
					juntar(e, texto, ",");
			}
			break;
	}
}

char verdadeiro(ListaGen *no){
	if(no->terminal == 'S')
		return no->no.texto[0]!='\0';
	if(no->terminal == 'U')
		return 0;
	if(no->terminal == 'A')
		return 1;
	return no->no.valor!=0 && !isnan(no->no.valor);
}

void indefinido(ListaGen *no){
	no->terminal = 'U';
	strcpy(no->no.texto, "undefined");
}

//escreve na tela do jeito do console.log, dentro do array o texto sai com aspas
void escreverValor(Estado *e, ListaGen *no, char aspas, int nivel){
	char texto[TAM_TEXTO];
	ListaGen *aux;
	
	if(no->terminal == 'A'){
		if(nivel > 20) //array que tem ele mesmo dentro
			escrever(e, "[...]", 0);
		else{
			escrever(e, "[", 0);
			aux = no->no.vetor->inicio;
			while(aux!=NULL){
				escreverValor(e, aux, 1, nivel+1);
				aux = aux->cauda;
				if(aux!=NULL)
					escrever(e, ", ", 0);
			}
			escrever(e, "]", 0);
		}
	}
	else{
		texto[0] = '\0';
		paraTexto(e, no, texto);
		if(no->terminal=='S' && aspas)
			escrever(e, "'", 0);
		escrever(e, texto, 0);
		if(no->terminal=='S' && aspas)
			escrever(e, "'", 0);
	}
}

// CONTAS

char iguais(ListaGen *a, ListaGen *b){
	if(a->terminal=='S' && b->terminal=='S')
		return strcmp(a->no.texto, b->no.texto)==0;
	if(a->terminal=='U' || b->terminal=='U')
		return a->terminal==b->terminal;
	if(a->terminal=='A' && b->terminal=='A')
		return a->no.vetor==b->no.vetor;
	return paraNumero(a)==paraNumero(b);
}

//o resultado fica no a
void calcula(Estado *e, ListaGen *a, char operador[], ListaGen *b){
	char texto[TAM_TEXTO];
	double x, y;
	int cmp;
	
	if(strcmp(operador, "+")==0 && (a->terminal=='S' || a->terminal=='A' || b->terminal=='S' || b->terminal=='A')){
		texto[0] = '\0';
		paraTexto(e, a, texto);
		paraTexto(e, b, texto);
		a->terminal = 'S';
		strcpy(a->no.texto, texto);
	}
	else{
		if(strcmp(operador, "==") == 0)
			mudaLogico(a, iguais(a, b));
		else{
			if(strcmp(operador, "!=") == 0)
				mudaLogico(a, !iguais(a, b));
			else{
				if(prioridade(operador)==4 && a->terminal=='S' && b->terminal=='S'){
					cmp = strcmp(a->no.texto, b->no.texto);
					x = cmp;
					y = 0;
				}
				else{
					x = paraNumero(a);
					y = paraNumero(b);
				}
				if(strcmp(operador, "+") == 0)
					mudaNumero(a, x+y);
				if(strcmp(operador, "-") == 0)
					mudaNumero(a, x-y);
				if(strcmp(operador, "*") == 0)
					mudaNumero(a, x*y);
				if(strcmp(operador, "/") == 0)
					mudaNumero(a, x/y);
				if(strcmp(operador, "%") == 0)
					mudaNumero(a, fmod(x, y));
				if(strcmp(operador, "**") == 0)
					mudaNumero(a, pow(x, y));
				if(strcmp(operador, "<") == 0)
					mudaLogico(a, x<y);
				if(strcmp(operador, ">") == 0)
					mudaLogico(a, x>y);
				if(strcmp(operador, "<=") == 0)
					mudaLogico(a, x<=y);
				if(strcmp(operador, ">=") == 0)
					mudaLogico(a, x>=y);
			}
		}
	}
}

// ARRAYS

//o sort do JavaScript compara como texto, por isso o 10 vem antes do 9
void ordenarVetor(Estado *e, Vetor *v){
	ListaGen *a, *b, aux;
	char textoA[TAM_TEXTO], textoB[TAM_TEXTO];
	
	for(a=v->inicio; a!=NULL; a=a->cauda){
		for(b=a->cauda; b!=NULL; b=b->cauda){
			textoA[0] = '\0';
			textoB[0] = '\0';
			paraTexto(e, a, textoA);
			paraTexto(e, b, textoB);
			//undefined vai sempre para o fim
			if((a->terminal=='U' && b->terminal!='U') || (b->terminal!='U' && strcmp(textoA, textoB)>0)){
				copiaValor(&aux, a);
				copiaValor(a, b);
				copiaValor(b, &aux);
			}
		}
	}
}

//no->cabeca e o array ou o texto e o resto da lista sao os parametros
void executaMetodo(Estado *e, ListaGen *no){
	ListaGen *base, *param, *aux, *nova;
	char metodo[TAM_TEXTO];
	Vetor *v;
	
	strcpy(metodo, no->no.texto);
	base = no->cabeca;
	param = base->cauda;
	
	if(strcmp(metodo, "toString") == 0){
		no->terminal = 'S';
		no->no.texto[0] = '\0';
		paraTexto(e, base, no->no.texto);
	}
	else{
		if(strcmp(metodo, "length")==0 && base->terminal=='S')
			mudaNumero(no, strlen(base->no.texto));
		else{
			if(base->terminal != 'A'){
				marcarErro(e, "So array tem", metodo);
				indefinido(no);
			}
			else{
				v = base->no.vetor;
				if(strcmp(metodo, "length") == 0)
					mudaNumero(no, tamanhoVetor(v));
				else{
					if(strcmp(metodo, "push")==0 || strcmp(metodo, "unshift")==0){
						aux = NULL; //ultimo que entrou no inicio
						while(param!=NULL){
							nova = criaNodo('U');
							copiaValor(nova, param);
							if(strcmp(metodo, "push") == 0)
								inserirFim(v, nova);
							else{
								if(aux == NULL){
									nova->cauda = v->inicio;
									v->inicio = nova;
								}
								else{
									nova->cauda = aux->cauda;
									aux->cauda = nova;
								}
								aux = nova;
							}
							param = param->cauda;
						}
						mudaNumero(no, tamanhoVetor(v));
					}
					else{
						if(strcmp(metodo, "shift")==0 || strcmp(metodo, "pop")==0){
							indefinido(no);
							if(v->inicio!=NULL){
								aux = NULL;
								nova = v->inicio;
								if(strcmp(metodo, "pop") == 0){
									while(nova->cauda!=NULL){
										aux = nova;
										nova = nova->cauda;
									}
								}
								if(aux == NULL)
									v->inicio = nova->cauda;
								else
									aux->cauda = NULL;
								copiaValor(no, nova);
								free(nova);
							}
						}
						else{
							if(strcmp(metodo, "sort")==0 && param==NULL){
								ordenarVetor(e, v);
								copiaValor(no, base);
							}
							else{
								marcarErro(e, "Metodo nao suportado:", metodo);
								indefinido(no);
							}
						}
					}
				}
			}
		}
	}
}

// PODA

//devolve onde o valor esta guardado, para poder mudar ele
//NULL se nao existe, a posicao do array que nao existe e criada
ListaGen *enderecoValor(Estado *e, ListaGen *alvo){
	Memoria *var;
	ListaGen *base, *achou;
	double pos;
	
	achou = NULL;
	if(alvo->terminal == 'I'){
		var = buscaVariavel(e, alvo->no.texto);
		if(var!=NULL){
			if(var->constante)
				marcarErro(e, "Nao pode mudar a constante", alvo->no.texto);
			achou = var->valor;
		}
	}
	else{
		if(alvo->terminal == '['){
			base = alvo->cabeca;
			podaLista(e, base->cauda);
			pos = paraNumero(base->cauda);
			base->cauda->cauda = NULL;
			destroi(&base->cauda);
			podaLista(e, base);
			if(!parou(e)){
				if(base->terminal != 'A')
					marcarErro(e, "Isso nao e um array", "");
				else{
					if(!(pos>=0 && pos==floor(pos) && pos<100000))
						marcarErro(e, "Posicao invalida no array", "");
					else{
						while(tamanhoVetor(base->no.vetor) <= pos){
							achou = criaNodo('U');
							indefinido(achou);
							inserirFim(base->no.vetor, achou);
						}
						achou = elemento(base->no.vetor, pos);
					}
				}
			}
		}
		else
			marcarErro(e, "Nao da para mudar o valor disso", "");
	}
	return achou;
}

void podaParametros(Estado *e, ListaGen *l){
	ListaGen *resto;
	
	while(l!=NULL && !parou(e)){
		//separa do resto, porque a podaLista resolve a lista toda
		resto = l->cauda;
		l->cauda = NULL;
		podaLista(e, l);
		l->cauda = resto;
		l = resto;
	}
}

//deixa no nodo so o valor dele
void podaNodo(Estado *e, ListaGen *no){
	Memoria *var;
	ListaGen *aux;
	double num;
	
	switch(no->terminal){
		case 'P':
			podaLista(e, no->cabeca);
			copiaValor(no, no->cabeca);
			break;
		
		case 'I':
			var = buscaVariavel(e, no->no.texto);
			if(var == NULL){
				marcarErro(e, "Variavel nao existe:", no->no.texto);
				indefinido(no);
			}
			else
				copiaValor(no, var->valor);
			break;
		
		case 'F':
			podaParametros(e, no->cabeca);
			if(no->cabeca == NULL)
				mudaNumero(no, NAN);
			else{
				if(strcmp(no->no.texto, "sqrt") == 0)
					mudaNumero(no, sqrt(paraNumero(no->cabeca)));
				else
					mudaNumero(no, fabs(paraNumero(no->cabeca)));
			}
			break;
		
		case 'L': //os parametros viram os elementos do array
			podaParametros(e, no->cabeca);
			no->terminal = 'A';
			no->no.vetor = criaVetor(e, no->cabeca);
			no->cabeca = NULL;
			break;
		
		case 'C':
			podaParametros(e, no->cabeca);
			if(parou(e))
				indefinido(no);
			else
				chamaFuncao(e, no);
			break;
		
		case '[':
			podaParametros(e, no->cabeca);
			aux = NULL;
			if(no->cabeca->terminal == 'A')
				aux = elemento(no->cabeca->no.vetor, paraNumero(no->cabeca->cauda));
			else{
				if(no->cabeca->terminal != 'S')
					marcarErro(e, "Isso nao e um array", "");
			}
			if(aux!=NULL)
				copiaValor(no, aux);
			else{
				num = paraNumero(no->cabeca->cauda);
				if(no->cabeca->terminal=='S' && num>=0 && num<strlen(no->cabeca->no.texto)){
					no->terminal = 'S';
					sprintf(no->no.texto, "%c", no->cabeca->no.texto[(int)num]);
				}
				else
					indefinido(no);
			}
			break;
		
		case '.':
			podaParametros(e, no->cabeca);
			if(parou(e))
				indefinido(no);
			else
				executaMetodo(e, no);
			break;
		
		case '+':
		case 'p':
			aux = enderecoValor(e, no->cabeca);
			if(aux == NULL){
				marcarErro(e, "Variavel nao existe:", no->cabeca->no.texto);
				indefinido(no);
			}
			else{
				if(!parou(e)){
					num = 1;
					if(strcmp(no->no.operador, "--") == 0)
						num = -1;
					num += paraNumero(aux);
					if(no->terminal == '+')
						mudaNumero(no, paraNumero(aux));
					else
						mudaNumero(no, num);
					mudaNumero(aux, num);
				}
				else
					indefinido(no);
			}
			break;
	}
	destroi(&no->cabeca);
}

//junta valor operador valor em um nodo so
void podaOperador(Estado *e, ListaGen *a){
	ListaGen *operador, *b;
	
	operador = a->cauda;
	b = operador->cauda;
	calcula(e, a, operador->no.operador, b);
	a->cauda = b->cauda;
	free(operador);
	free(b);
}

//nodo que vem antes do operador, NULL se nao tem nenhum com essa prioridade
ListaGen *antesOperador(ListaGen *l, int nivel, char ultimo){
	ListaGen *achou = NULL;
	
	while(l->cauda!=NULL && (achou==NULL || ultimo)){
		if(prioridade(l->cauda->no.operador) == nivel)
			achou = l;
		l = l->cauda->cauda;
	}
	return achou;
}

//resolve a lista toda, no fim sobra so o primeiro nodo com o resultado
void podaLista(Estado *e, ListaGen *l){
	ListaGen *aux, *operador, *resto;
	int nivel;
	
	if(l->terminal == 'O'){ //!x ou -x
		podaNodo(e, l->cauda);
		if(strcmp(l->no.operador, "!") == 0)
			mudaLogico(l, !verdadeiro(l->cauda));
		else{
			if(strcmp(l->no.operador, "-") == 0)
				mudaNumero(l, -paraNumero(l->cauda));
			else
				mudaNumero(l, paraNumero(l->cauda));
		}
		destroi(&l->cauda);
	}
	else{
		nivel = 7;
		aux = antesOperador(l, 7, 0);
		if(aux == NULL){
			nivel = 6;
			aux = antesOperador(l, 6, 0);
		}
		if(aux!=NULL){
			//com || e && a segunda parte so e resolvida se precisar
			operador = aux->cauda;
			resto = operador->cauda;
			operador->cauda = NULL;
			aux->cauda = NULL;
			destroi(&operador);
			podaLista(e, l);
			if(!parou(e) && verdadeiro(l)==(nivel==6)){
				podaLista(e, resto);
				copiaValor(l, resto);
			}
			destroi(&resto);
		}
		else{
			//primeiro os valores, depois os operadores pela prioridade
			aux = l;
			while(aux!=NULL && !parou(e)){
				podaNodo(e, aux);
				aux = aux->cauda;
				if(aux!=NULL)
					aux = aux->cauda;
			}
			if(!parou(e)){
				for(nivel=1; nivel<=5; nivel++){
					//2**3**2 e da direita para a esquerda, os outros da esquerda para a direita
					aux = antesOperador(l, nivel, nivel==1);
					while(aux!=NULL){
						podaOperador(e, aux);
						aux = antesOperador(l, nivel, nivel==1);
					}
				}
			}
			else{
				destroi(&l->cauda);
				destroi(&l->cabeca);
				indefinido(l);
			}
		}
	}
}
