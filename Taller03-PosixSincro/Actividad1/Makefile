# ============================================
# Makefile Actividad 1 - Productor-Consumidor
# Sincronización con Semáforos Named POSIX
# Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
# ============================================

CC = gcc
CFLAGS = -Wall -Wextra -pthread -O2
LDFLAGS = -lrt -lpthread

# Ejecutables
TARGETS = producer consumer

# Archivos fuente
PRODUCER_SRC = producer.c
CONSUMER_SRC = consumer.c
HEADERS = shared.h

all: $(TARGETS)
	@echo "Actividad 1 compilada exitosamente"

producer: $(PRODUCER_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

consumer: $(CONSUMER_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Regla para ejecutar demostración
run-demo:
	@echo "Iniciando productor en 2 segundos..."
	@./producer & sleep 2 && ./consumer

clean:
	rm -f $(TARGETS) *.o
	@echo "Actividad 1 limpiada"
