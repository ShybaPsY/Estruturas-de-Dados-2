# Estruturas de Dados II

Exercícios e trabalhos da matéria de Estruturas de Dados II, em C.

Os TADs ficam em arquivos `.h` e cada `.c` é um programa. É só abrir o `.c` no Dev-C++ e rodar. Só o interpretador precisa do Windows, por causa das teclas e das cores do terminal.

## Exercícios

| Pasta | Conteúdo |
|---|---|
| `Listas dinamicas` | pilha, fila, fila com prioridade e lista duplamente encadeada |
| `String Dinamica` | string em lista encadeada: copiar, concatenar, remover, inserir, comparar e buscar |
| `Listas Multiplas` | livros, autores e editoras ligados por várias listas, montadas a partir de um arquivo |
| `Exercicios ListaGen` | lista generalizada: ordenar, inserir e excluir por nível, virar fila, categorias de filmes e polinômios |
| `Expressoes Matematicas` | resolve uma expressão montando uma lista generalizada e podando os nodos até sobrar o resultado |
| `Matriz Esparsa` | matriz esparsa com lista cruzada: inserir, excluir, somar e multiplicar |
| `Arvores` | ABB com ponteiros, em arquivo e em vetor, percursos recursivos e iterativos, e AVL |

## Trabalho Huffman ED2

Dois programas: o `codificador.c` monta a árvore de Huffman com as palavras de um texto e grava a frase codificada bit a bit, e o `decodificador.c` lê os arquivos e recupera a frase.

## Trabalho Interpretador JavaScript ED2

Executa um programa em JavaScript passo a passo, mostrando a linha atual, a memória e a saída.

| Tecla | O que faz |
|---|---|
| F7 | abre um arquivo `.js` |
| F8 | executa, ENTER passa para a próxima linha |
| F9 | mostra a pilha de variáveis |
| F10 | mostra a saída dos `console.log` |
| ESC | para o programa ou sai |

Tudo é feito com listas: o código é uma lista de linhas com uma lista de tokens em cada uma, as variáveis ficam em uma pilha dinâmica junto com o endereço de quem chamou a função, e as expressões e os arrays são listas generalizadas.

Funciona com funções (recursivas também), `if`/`else`, `while`, `do-while`, `for`, `&&`, `||`, `!`, arrays com `push`, `pop`, `shift`, `unshift`, `sort` e `length`, `Math.sqrt`, `Math.abs`, `parseInt`, `toString`, `console.log` e `console.table`. Não tem objetos nem funções dentro de variáveis.

Na pasta `programas` tem exemplos para abrir. Para compilar basta o `main.c`, ele inclui os outros arquivos.
