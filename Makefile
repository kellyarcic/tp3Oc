# Variáveis de configuração
CC = gcc
CFLAGS = -Wall -Wextra -g -I include
SRC = src/main.c src/cpu.c src/ram.c src/mmu.c
OBJ = $(SRC:.c=.o)
TARGET = simulador

# Regra principal (executada ao digitar apenas 'make')
all: $(TARGET) criar_pasta

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

# Regra para compilar os arquivos .c em .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Garante que a pasta do disco exista
criar_pasta:
	@mkdir -p disco

# Limpa os arquivos temporários de compilação
clean:
	rm -f src/*.o $(TARGET)

# Limpa o disco virtual (apaga os blocos .txt)
clean_disco:
	rm -f disco/*.txt

# Limpa absolutamente tudo
reset: clean clean_disco