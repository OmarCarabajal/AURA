# AURA Aprende Usando Respuesta y Acierto 
# Fichero: makefile
# Autor: Omar Carabajal (c) 
# Fecha: 2018
# Última modificación : 12/12/26 01:58
# 
# Este programa es software libre: puedes redistribuirlo y/o modificarlo 
# bajo los términos de la Licencia Pública General GNU (GPL) versión 3, 
# o (a tu elección) cualquier versión posterior publicada por la 
# Free Software Foundation.
# Este programa se distribuye SIN NINGUNA GARANTÍA. Para más detalles,
# consulta el archivo LICENSE incluido en la raíz del proyecto o visita
# <https://gnu.org>.

CC = gcc
CFLAGS = -Wall -Wextra -I src/include
LDFLAGS = -lncurses
SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)
TARGET = aura

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $@

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build/*.o $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run