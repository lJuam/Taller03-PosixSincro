# ============================================
# Makefile Actividad 2 - Pthreads Sincronización
# Sistema Productor-Spooler con Pthreads
# Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
# ============================================

CC = gcc
CFLAGS = -Wall -Wextra -pthread -O2
LDFLAGS = -lpthread

# Ejecutable
TARGET = posixSincro

# Archivos fuente
SRC = posixSincro.c

all: $(TARGET)
	@echo "Actividad 2 compilada exitosamente"

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Regla para ejecutar
run: $(TARGET)
	@echo "Ejecutando sistema de sincronización con pthreads..."
	@./$(TARGET)

clean:
	rm -f $(TARGET) *.o
	@echo "Actividad 2 limpiada"
