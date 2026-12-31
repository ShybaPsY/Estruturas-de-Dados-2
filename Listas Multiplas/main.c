#include "tad.h"

int main(){
	Editora *pEditora = NULL;
	Autor *pAutor = NULL;
	char titulo[100] = "Estruturas de dados usando C";
	
	importarTexto("livros.txt", "livros.dat");
	construir("livros.dat", &pEditora, &pAutor);
	
	printf("------ LIVROS DE CADA AUTOR ------\n");
	livrosPorAutor(pEditora, pAutor);
	
	printf("\n------ LIVROS DE CADA EDITORA ------\n");
	livrosPorEditora(pEditora);
	
	printf("\n------ EXCLUSAO ------\n");
	if(excluirLivro("livros.dat", pEditora, titulo))
		printf("Livro excluido: %s\n", titulo);
	else
		printf("Livro nao encontrado: %s\n", titulo);
	
	printf("\n------ LIVROS DE CADA EDITORA ------\n");
	livrosPorEditora(pEditora);
	
	printf("\n------ AUTORES SEM LIVRO ------\n");
	autoresSemLivro(pEditora, pAutor);
	
	liberarTudo(&pEditora, &pAutor);
	return 0;
}
