# Interpretador JavaScript - Estruturas de Dados II

## Descrição
Este é um interpretador (simulador de execução) de um subconjunto de JavaScript implementado em C99, utilizando exclusivamente listas encadeadas e listas generalizadas conforme especificações da disciplina.

## Professor
Francisco Assis da Silva  
Disciplina: Estruturas de Dados II

## Características Implementadas

### Funcionalidades JavaScript Suportadas
- ✅ Funções com parâmetros e `return`
- ✅ Expressões aritméticas: `+`, `-`, `*`, `/`, `%`, `**`  
- ✅ Comparações: `==`, `!=`, `>`, `<`, `>=`, `<=`
- ✅ Operadores lógicos: `&&`, `||`, `!`
- ✅ Estruturas de controle: `if/else`, `while`, `do-while`, `for`
- ✅ Declaração de variáveis: `let`
- ✅ Arrays simulados com Lista Generalizada
- ✅ Métodos de array: `push`, `pop`, `shift`, `unshift`, `sort`, `length`
- ✅ Saída formatada: `console.log(...)`
- ✅ Funções matemáticas: `Math.sqrt`, `Math.abs`

### Interface de Stepping
- ✅ **F7** - Abrir arquivo JavaScript
- ✅ **F8** - Executar passo a passo (ENTER também funciona)
- ✅ **F9** - Visualizar Memória RAM (pilha de frames)
- ✅ **F10** - Visualizar Tela (console de saída)

### Restrições Seguidas
- ✅ C99 padrão (`-std=c99 -Wall -Wextra`)
- ✅ Sem `const`, `unsigned`, `exit()`, `strtok()`
- ✅ Nomes de funções e variáveis em português
- ✅ Leitura linha por linha com `fgetc` + `realloc`
- ✅ Apenas bibliotecas padrão C
- ✅ Uso exclusivo de listas encadeadas e generalizadas

## Estrutura do Projeto

```
Trabalho_Primeiro_Bimestre/
├── src/
│   ├── lista_gen.h/c      # TAD Lista Generalizada
│   ├── pilha.h/c          # TAD Pilha
│   ├── tokens.h/c         # Tokenização sem strtok
│   ├── parser.h/c         # Análise sintática 
│   ├── avaliador.h/c      # Avaliação de expressões
│   ├── runtime.h/c        # Controle de execução
│   └── ui.h/c             # Interface de stepping
├── tests/
│   └── prog1.js           # Arquivo de teste obrigatório
├── main.c                 # Programa principal
├── Makefile               # Sistema de build
└── README.md              # Este arquivo
```

## Compilação e Execução

### Compilar o projeto:
```bash
make
```

### Executar o interpretador:
```bash
# Modo interativo (use F7 para abrir arquivo)
./interprete

# Carregando arquivo diretamente
./interprete tests/prog1.js

# Executar teste obrigatório
make test
```

### Outros comandos úteis:
```bash
make clean      # Remove arquivos temporários
make distclean  # Remove executável
make info       # Informações do projeto
make check      # Verifica sintaxe
make debug      # Compila versão debug
make memcheck   # Verifica vazamentos (requer valgrind)
```

## Uso do Interpretador

### Controles da Interface
- **F7** ou **7** - Abrir arquivo JavaScript
- **F8** ou **8** - Executar próximo passo
- **F9** ou **9** - Mostrar memória RAM
- **F10** ou **0** - Mostrar console
- **ENTER** - Avançar linha (durante execução)
- **ESC** ou **Q** - Sair

### Exemplo de Execução
1. Execute `./interprete tests/prog1.js`
2. Use F8 ou ENTER para avançar linha por linha
3. Use F9 para ver a pilha de variáveis com endereços simbólicos
4. Use F10 para ver a saída do `console.log`

## Arquitetura Interna

### Representação do Programa
- **Lista vertical**: cada nó representa uma linha do código
- **Lista horizontal**: cada nó representa um token da linha
- Ponteiros para linha atual e última executada

### Pilha de Execução
- Lista encadeada de frames de função
- Cada frame contém variáveis locais e ponteiro de retorno
- Exibição em formato tabular: `&` (endereço), `identificador`, `valor`, `ponteiro`

### Expressões Matemáticas
- Lista Generalizada com tipos: V(valor), O(operador), F(função)
- Avaliação por "poda" de subárvores respeitando precedência
- Uso de duas pilhas (valores e operadores) por nível

### Arrays JavaScript
- Implementados como Lista Generalizada
- Suporte a `array[i]`, `array.length`
- Métodos modificam a própria estrutura da lista

## Teste Obrigatório

O arquivo `tests/prog1.js` contém o teste especificado:

```javascript
function calcula(x, y) {
    return x + y;
}
let a = 5;
let b = 10;
let c = 0;
c = calcula(a, b);
console.log(a, b, c);
a = calcula(7, a+b+c);
console.log("7", a+b+c, a);
c = calcula(a*b, a/b);
console.log(a*b, a/b, c);
a = calcula(b, b+b);
let msg = 'resultado = ';
console.log(msg, a, b, c);
```

### Resultado Esperado
- Stepping funcional linha por linha
- Pilha de variáveis com endereços simbólicos
- Chamadas de função com empilhamento/desempilhamento correto
- Saída no console: valores calculados e strings

## Implementação Técnica

### Módulos Principais
1. **Lista Generalizada**: Estrutura base com union + flag terminal
2. **Pilha**: TAD genérico para frames de execução  
3. **Tokenização**: Scanner sem `strtok`, com suporte a operadores de 2 chars
4. **Parser**: Reconhecimento de comandos JavaScript
5. **Avaliador**: Execução de comandos e expressões
6. **Runtime**: Controle de fluxo e chamadas de função
7. **UI**: Interface de stepping com F7-F10

### Características Técnicas
- Gerenciamento manual de memória (malloc/free)
- Sem vazamentos de memória aparentes
- Suporte a linhas de tamanho arbitrário
- Tratamento robusto de tokens e expressões
- Interface multiplataforma (Windows/Unix)

## Critérios Atendidos
- ✅ Compila sem warnings relevantes (C99)
- ✅ Passa no teste `tests/prog1.js`
- ✅ Stepping e visualização funcionais
- ✅ Controle de retorno para linha chamadora
- ✅ Todas as restrições cumpridas
- ✅ Arquivos organizados conforme especificação

---

**Nota**: Este interpretador foi desenvolvido exclusivamente para fins didáticos, seguindo rigorosamente as especificações da disciplina de Estruturas de Dados II.
