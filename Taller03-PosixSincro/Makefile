# ============================================
# Makefile Principal - Taller PosixSincro
# Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
# Fecha: 12 de noviembre 2025
# ============================================

all: actividad1 actividad2
	@echo "======================================"
	@echo "Compilación completa exitosa"
	@echo "======================================"

actividad1:
	@echo "Compilando Actividad 1 (Productor-Consumidor)..."
	@cd Actividad1 && $(MAKE)

actividad2:
	@echo "Compilando Actividad 2 (Pthreads)..."
	@cd Actividad2 && $(MAKE)

clean:
	@echo "Limpiando archivos generados..."
	@cd Actividad1 && $(MAKE) clean
	@cd Actividad2 && $(MAKE) clean
	@echo "Limpieza completada"

help:
	@echo "Uso del Makefile:"
	@echo "  make          - Compila ambas actividades"
	@echo "  make actividad1 - Compila solo Actividad 1"
	@echo "  make actividad2 - Compila solo Actividad 2"
	@echo "  make clean    - Elimina archivos compilados"
	@echo "  make help     - Muestra esta ayuda"
