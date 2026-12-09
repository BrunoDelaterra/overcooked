CC = gcc

CFLAGS = -std=c23 -Wall -Wextra -Wpedantic -g -Iinclude

TARGET = jogo

# Arquivos fonte
SRC = $(wildcard src/*.c)

# Arquivos objeto
OBJ = $(SRC:.c=.o)

# Arquivos objeto sem a main
LIB_OBJ = $(filter-out src/main.o, $(OBJ))

# Arquivos de teste
TEST_SRC = $(wildcard tests/*.c)
TEST_OBJ = $(TEST_SRC:.c=.o)
TEST_BIN = $(TEST_SRC:.c=)

.PHONY: all run clean test
.SECONDARY: $(TEST_OBJ)

# Compilacao do jogo
all: $(TARGET)

# Linkedicao
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

# Compilacao dos arquivos fonte
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compilacao dos arquivos de teste
tests/%.o: tests/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Linkedicao dos testes
tests/%: tests/%.o $(LIB_OBJ)
	$(CC) $^ -o $@

# Executa o jogo
run: $(TARGET)
	./$(TARGET)

# Executa os testes
test: $(TEST_BIN)
	@set -e; for teste in $(TEST_BIN); do \
		echo "Executando $$teste"; \
		./$$teste; \
		echo ""; \
	done

# Remove os arquivos gerados
clean:
	rm -f $(OBJ) $(TEST_OBJ) $(TEST_BIN) $(TARGET)
