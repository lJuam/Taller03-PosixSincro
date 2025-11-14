/*
 * Archivo: producer.c
 * Descripción: Proceso productor que genera elementos y los coloca en buffer compartido
 * Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
 * Fecha: 12 de noviembre 2025
 * Materia: Sistemas Operativos
 * 
 * Funcionamiento:
 * - Crea semáforos named para sincronización
 * - Crea memoria compartida para el buffer
 * - Produce 10 elementos y los inserta en el buffer
 * - Utiliza semáforos para controlar espacios vacíos/llenos
 */

#include "shared.h"

int main() {
    // Crear/abrir semáforos
    // vacio: inicializado con BUFFER (10 espacios disponibles)
    // lleno: inicializado con 0 (sin elementos)
    sem_t *vacio = sem_open("/vacio", O_CREAT, 0644, BUFFER);
    sem_t *lleno = sem_open("/lleno", O_CREAT, 0644, 0);
    
    if (vacio == SEM_FAILED || lleno == SEM_FAILED) {
        perror("sem_open");
        exit(EXIT_FAILURE);
    }

    // Crear memoria compartida
    int shm_fd = shm_open("/memoria_compartida", O_CREAT | O_RDWR, 0644);
    if (shm_fd < 0) {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }
    
    // Establecer tamaño de la memoria compartida
    ftruncate(shm_fd, sizeof(compartir_datos));

    // Mapear memoria compartida al espacio de direcciones del proceso
    compartir_datos *compartir = mmap(NULL, sizeof(compartir_datos), 
                                      PROT_READ | PROT_WRITE, MAP_SHARED, 
                                      shm_fd, 0);
    
    // Inicializar índice de entrada
    compartir->entrada = 0;

    printf("=== PRODUCTOR INICIADO ===\n");
    
    // Producir 10 elementos
    for (int i = 1; i <= 10; i++) {
        // Esperar si el buffer está lleno (decrementar 'vacio')
        sem_wait(vacio);
        
        // SECCIÓN CRÍTICA: insertar elemento
        compartir->bus[compartir->entrada] = i;
        printf("Productor: Produce %d (posición %d)\n", i, compartir->entrada);
        
        // Avanzar índice circular
        compartir->entrada = (compartir->entrada + 1) % BUFFER;
        
        // Señalar que hay un nuevo elemento (incrementar 'lleno')
        sem_post(lleno);
        
        sleep(1);  // Simular tiempo de producción
    }

    printf("=== PRODUCTOR FINALIZADO ===\n");

    // Liberar recursos
    munmap(compartir, sizeof(compartir_datos));
    close(shm_fd);
    sem_close(vacio);
    sem_unlink("/vacio");
    shm_unlink("/memoria_compartida");
    
    return 0;
}