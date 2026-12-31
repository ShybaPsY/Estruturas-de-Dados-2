// LEITURA DO PROGRAMA: arquivo -> lista de listas

char ehNome(char c){
	return isalnum((unsigned char)c) || c=='_' || c=='$';
}

//operadores de dois caracteres
char ehDuplo(char a, char b){
	if(b == '=')
		return a=='=' || a=='!' || a=='<' || a=='>' || a=='+' || a=='-' || a=='*' || a=='/' || a=='%';
	return a==b && (a=='&' || a=='|' || a=='+' || a=='-' || a=='*');
}

//pega o proximo token da linha, devolve 0 quando acabou
//*comentario fica em 1 enquanto o comentario de varias linhas nao fecha
char proximoToken(Estado *e, char texto[], int *pos, char token[], char *comentario){
	int i;
	char aspas;
	
	do{
		if(*comentario){
			while(texto[*pos]!='\0' && !(texto[*pos]=='*' && texto[*pos+1]=='/')){
				(*pos)++;
			}
			if(texto[*pos] != '\0'){
				*comentario = 0;
				(*pos) += 2;
			}
		}
		while(isspace((unsigned char)texto[*pos])){
			(*pos)++;
		}
		if(texto[*pos]=='/' && texto[*pos+1]=='*'){
			*comentario = 1;
			(*pos) += 2;
		}
	}while(*comentario && texto[*pos]!='\0');
	
	if(texto[*pos]=='\0' || (texto[*pos]=='/' && texto[*pos+1]=='/'))
		return 0;
	
	i = 0;
	if(texto[*pos]=='"' || texto[*pos]=='\''){
		//o texto fica com as aspas do comeco, para nao confundir com variavel
		aspas = texto[*pos];
		token[i] = '"';
		i++;
		(*pos)++;
		while(texto[*pos]!='\0' && texto[*pos]!=aspas){
			if(texto[*pos]=='\\' && texto[*pos+1]!='\0'){
				(*pos)++;
				if(texto[*pos] == 'n')
					texto[*pos] = '\n';
				if(texto[*pos] == 't')
					texto[*pos] = '\t';
			}
			if(i < TAM_TOKEN-1){
				token[i] = texto[*pos];
				i++;
			}
			(*pos)++;
		}
		if(texto[*pos] == aspas)
			(*pos)++;
		else
			marcarErro(e, "Faltou fechar as aspas", "");
	}
	else{
		if(isdigit((unsigned char)texto[*pos]) || (texto[*pos]=='.' && isdigit((unsigned char)texto[*pos+1]))){
			while((isdigit((unsigned char)texto[*pos]) || texto[*pos]=='.') && i<TAM_TOKEN-1){
				token[i] = texto[*pos];
				i++;
				(*pos)++;
			}
			//expoente, ex: 1e3 ou 2.5e-4
			if(tolower(texto[*pos])=='e' && (isdigit((unsigned char)texto[*pos+1]) ||
				((texto[*pos+1]=='-' || texto[*pos+1]=='+') && isdigit((unsigned char)texto[*pos+2])))){
				//copia o e com o sinal e depois os digitos
				do{
					if(i < TAM_TOKEN-1){
						token[i] = texto[*pos];
						i++;
					}
					(*pos)++;
				}while(isdigit((unsigned char)texto[*pos]) || tolower(texto[*pos-1])=='e');
			}
		}
		else{
			if(ehNome(texto[*pos])){
				while(ehNome(texto[*pos]) && i<TAM_NOME-1){
					token[i] = texto[*pos];
					i++;
					(*pos)++;
				}
				if(ehNome(texto[*pos])){
					marcarErro(e, "Nome muito grande:", token);
					while(ehNome(texto[*pos])){
						(*pos)++;
					}
				}
			}
			else{
				token[0] = texto[*pos];
				i = 1;
				if(ehDuplo(texto[*pos], texto[*pos+1])){
					token[1] = texto[*pos+1];
					i = 2;
				}
				(*pos) += i;
			}
		}
	}
	token[i] = '\0';
	return 1;
}

void inserirToken(Linha *linha, char texto[]){
	Token *nova = (Token*)malloc(sizeof(Token));
	Token *aux;
	
	strcpy(nova->token, texto);
	nova->prox = NULL;
	if(linha->pTokens == NULL)
		linha->pTokens = nova;
	else{
		aux = linha->pTokens;
		while(aux->prox!=NULL){
			aux = aux->prox;
		}
		aux->prox = nova;
	}
}

//troca o } que fecha a funcao por fim-func
void marcarFimFuncao(Linha *linha, Token *token){
	int abertas;
	char achou;
	
	abertas = 0;
	achou = 0;
	while(linha!=NULL && !achou){
		while(token!=NULL && !achou){
			if(strcmp(token->token, "{") == 0)
				abertas++;
			if(strcmp(token->token, "}")==0 || strcmp(token->token, "fim-func")==0){
				abertas--;
				if(abertas == 0){
					strcpy(token->token, "fim-func");
					achou = 1;
				}
			}
			token = token->prox;
		}
		linha = linha->prox;
		if(linha!=NULL)
			token = linha->pTokens;
	}
}

//procura as funcoes e confere se toda chave tem o seu par
void prepararPrograma(Estado *e){
	Linha *linha;
	Token *token;
	int abertas;
	
	abertas = 0;
	for(linha=e->pPrograma; linha!=NULL; linha=linha->prox){
		for(token=linha->pTokens; token!=NULL; token=token->prox){
			if(strcmp(token->token, "function") == 0)
				marcarFimFuncao(linha, token);
			if(strcmp(token->token, "{") == 0)
				abertas++;
			if(strcmp(token->token, "}")==0 || strcmp(token->token, "fim-func")==0)
				abertas--;
			if(abertas < 0){
				e->linha = linha;
				marcarErro(e, "Tem } sem o { dele", "");
			}
		}
	}
	if(abertas > 0)
		marcarErro(e, "Faltou fechar um {", "");
}

//devolve 0 se nao conseguiu abrir o arquivo
char abrirPrograma(Estado *e, char nomeArq[]){
	FILE *arq;
	Linha *nova, *fim;
	char texto[TAM_LINHA], token[TAM_TOKEN], comentario;
	int endereco, pos;
	
	arq = fopen(nomeArq, "r");
	if(arq == NULL)
		return 0;
	
	limparPrograma(e);
	sprintf(e->nomeArq, "%.99s", nomeArq);
	fim = NULL;
	endereco = 300;
	comentario = 0;
	while(fgets(texto, TAM_LINHA, arq) != NULL){
		nova = (Linha*)malloc(sizeof(Linha));
		nova->endereco = endereco;
		nova->pTokens = NULL;
		nova->ant = fim;
		nova->prox = NULL;
		if(fim == NULL)
			e->pPrograma = nova;
		else
			fim->prox = nova;
		fim = nova;
		e->linha = nova;
		
		if(strlen(texto)==TAM_LINHA-1 && texto[TAM_LINHA-2]!='\n')
			marcarErro(e, "Linha muito grande", "");
		texto[strcspn(texto, "\r\n")] = '\0';
		strcpy(nova->texto, texto);
		
		pos = 0;
		while(proximoToken(e, texto, &pos, token, &comentario)){
			inserirToken(nova, token);
		}
		endereco += 12;
	}
	fclose(arq);
	
	prepararPrograma(e);
	e->invalido = parou(e);
	return 1;
}
