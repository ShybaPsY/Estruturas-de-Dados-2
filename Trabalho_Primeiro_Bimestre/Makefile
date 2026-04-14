# Makefile para Interpretador JavaScript
# Estruturas de Dados II - Prof. Francisco Assis da Silva

# Compilador e flags
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
LDFLAGS = -lm

# Diretorios
SRCDIR = src
TESTDIR = tests
OBJDIR = obj

# Nome do executavel
TARGET = interprete

# Arquivos fonte
SOURCES = main.c \
          $(SRCDIR)/lista_gen.c \
          $(SRCDIR)/pilha.c \
          $(SRCDIR)/tokens.c \
          $(SRCDIR)/parser.c \
          $(SRCDIR)/avaliador.c \
          $(SRCDIR)/runtime.c \
          $(SRCDIR)/ui.c

# Arquivos objeto
OBJECTS = $(SOURCES:.c=.o)

# Regra principal
all: $(TARGET)

# Cria diretorio de objetos se nao existir
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Compila o executavel
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "=== Compilacao concluida com sucesso! ==="
	@echo "Execute: ./$(TARGET) para iniciar o interpretador"
	@echo "Ou: ./$(TARGET) $(TESTDIR)/prog1.js para testar"

# Regra generica para arquivos objeto
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compila e executa
run: $(TARGET)
	./$(TARGET)

# Compila e executa com arquivo de teste
test: $(TARGET)
	@echo "=== Executando teste com prog1.js ==="
	./$(TARGET) $(TESTDIR)/prog1.js

# Compila e executa com arquivo personalizado
run-file: $(TARGET)
	@echo "Digite o nome do arquivo JavaScript:"
	@read arquivo; ./$(TARGET) $$arquivo

# Verifica sintaxe sem compilar
check:
	$(CC) $(CFLAGS) -fsyntax-only $(SOURCES)

# Remove arquivos temporarios
clean:
	rm -f $(OBJECTS)
	rm -f *~
	rm -f $(SRCDIR)/*~
	@echo "Arquivos temporarios removidos"

# Remove executavel e objetos
distclean: clean
	rm -f $(TARGET)
	@echo "Executavel removido"

# Cria arquivo de teste se nao existir
create-test:
	@if [ ! -f $(TESTDIR)/prog1.js ]; then \
		mkdir -p $(TESTDIR); \
		echo "function calcula(x, y) {" > $(TESTDIR)/prog1.js; \
		echo "    return x + y;" >> $(TESTDIR)/prog1.js; \
		echo "}" >> $(TESTDIR)/prog1.js; \
		echo "let a = 5;" >> $(TESTDIR)/prog1.js; \
		echo "let b = 10;" >> $(TESTDIR)/prog1.js; \
		echo "let c = 0;" >> $(TESTDIR)/prog1.js; \
		echo "c = calcula(a, b);" >> $(TESTDIR)/prog1.js; \
		echo "console.log(a, b, c);" >> $(TESTDIR)/prog1.js; \
		echo "a = calcula(7, a+b+c);" >> $(TESTDIR)/prog1.js; \
		echo "console.log(\"7\", a+b+c, a);" >> $(TESTDIR)/prog1.js; \
		echo "c = calcula(a*b, a/b);" >> $(TESTDIR)/prog1.js; \
		echo "console.log(a*b, a/b, c);" >> $(TESTDIR)/prog1.js; \
		echo "a = calcula(b, b+b);" >> $(TESTDIR)/prog1.js; \
		echo "let msg = 'resultado = ';" >> $(TESTDIR)/prog1.js; \
		echo "console.log(msg, a, b, c);" >> $(TESTDIR)/prog1.js; \
		echo "Arquivo de teste criado: $(TESTDIR)/prog1.js"; \
	else \
		echo "Arquivo de teste ja existe: $(TESTDIR)/prog1.js"; \
	fi

# Exibe informacoes sobre o projeto
info:
	@echo "=== Interpretador JavaScript - Informacoes do Projeto ==="
	@echo "Disciplina: Estruturas de Dados II"
	@echo "Professor: Francisco Assis da Silva"
	@echo ""
	@echo "Arquivos fonte:"
	@for src in $(SOURCES); do echo "  - $$src"; done
	@echo ""
	@echo "Compilador: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Bibliotecas: $(LDFLAGS)"
	@echo ""
	@echo "Comandos disponiveis:"
	@echo "  make          - Compila o projeto"
	@echo "  make run      - Compila e executa"
	@echo "  make test     - Compila e executa com prog1.js"
	@echo "  make check    - Verifica sintaxe"
	@echo "  make clean    - Remove arquivos temporarios"
	@echo "  make distclean- Remove tudo"
	@echo "  make info     - Exibe estas informacoes"

# Instala dependencias (se necessario)
install-deps:
	@echo "Verificando dependencias..."
	@which gcc > /dev/null || (echo "ERRO: gcc nao encontrado" && exit 1)
	@echo "gcc: OK"
	@echo "Todas as dependencias estao instaladas"

# Debug - compila com informacoes de debug
debug: CFLAGS += -DDEBUG -O0
debug: $(TARGET)
	@echo "Versao de debug compilada"

# Release - compila otimizado
release: CFLAGS += -O2 -DNDEBUG
release: $(TARGET)
	@echo "Versao de release compilada"

# Verifica vazamentos de memoria (requer valgrind)
memcheck: $(TARGET)
	@which valgrind > /dev/null || (echo "ERRO: valgrind nao encontrado" && exit 1)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) $(TESTDIR)/prog1.js

# Conta linhas de codigo
count:
	@echo "=== Contagem de Linhas ==="
	@wc -l $(SOURCES) $(SRCDIR)/*.h | sort -n
	@echo ""
	@echo "Total de arquivos: $$(echo $(SOURCES) $(SRCDIR)/*.h | wc -w)"

# Cria backup do projeto
backup:
	@DATE=$$(date +%Y%m%d_%H%M%S); \
	tar -czf backup_interpretador_$$DATE.tar.gz \
		$(SOURCES) $(SRCDIR)/*.h Makefile $(TESTDIR)/ README.md 2>/dev/null || \
	tar -czf backup_interpretador_$$DATE.tar.gz \
		$(SOURCES) $(SRCDIR)/*.h Makefile $(TESTDIR)/; \
	echo "Backup criado: backup_interpretador_$$DATE.tar.gz"

# Phony targets
.PHONY: all run test check clean distclean info install-deps debug release memcheck count backup create-test run-file

# Dependencias dos headers
main.o: $(SRCDIR)/runtime.h $(SRCDIR)/ui.h
$(SRCDIR)/lista_gen.o: $(SRCDIR)/lista_gen.h
$(SRCDIR)/pilha.o: $(SRCDIR)/pilha.h
$(SRCDIR)/tokens.o: $(SRCDIR)/tokens.h $(SRCDIR)/lista_gen.h
$(SRCDIR)/parser.o: $(SRCDIR)/parser.h $(SRCDIR)/tokens.h $(SRCDIR)/lista_gen.h
$(SRCDIR)/avaliador.o: $(SRCDIR)/avaliador.h $(SRCDIR)/lista_gen.h $(SRCDIR)/parser.h $(SRCDIR)/pilha.h
$(SRCDIR)/runtime.o: $(SRCDIR)/runtime.h $(SRCDIR)/tokens.h $(SRCDIR)/parser.h $(SRCDIR)/avaliador.h $(SRCDIR)/pilha.h
$(SRCDIR)/ui.o: $(SRCDIR)/ui.h $(SRCDIR)/runtime.h
