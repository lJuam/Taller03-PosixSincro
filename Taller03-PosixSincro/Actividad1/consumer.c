/*
 * Archivo: consumer.c
 * Descripción: Proceso consumidor que extrae elementos del buffer compartido
 * Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
 * Fecha: 12 de noviembre 2025
 * Materia: Sistemas Operativos
 * 
 * Funcionamiento:
 * - Abre los semáforos creados por el productor
 * - Accede a la memoria compartida
 * - Consume 10 elementos del buffer
 * - Utiliza semáforos para sincronización con productor
 */

#include "shared.h"

int main() {
    // Abrir semáforos existentes (sin O_CREAT)
    sem_t *vacio = sem_open("/vacio", 0);
    sem_t *lleno = sem_open("/lleno", 0);
    
    if (vacio == SEM_FAILED || lleno == SEM_FAILED) {
        perror("sem_open - Asegúrese de ejecutar primero el productor");
        exit(EXIT_FAILURE);
    }

    // Abrir memoria compartida existente
    int fd_compartido = shm_open("/memoria_compartida", O_RDWR, 0644);
    if (fd_compartido < 0) {
        perror("shm_open - Asegúrese de ejecutar primero el productor");
        exit(EXIT_FAILURE);
    }

    // Mapear memoria compartida
    compartir_datos *compartir = mmap(NULL, sizeof(compartir_datos), 
                                      PROT_READ | PROT_WRITE, MAP_SHARED, 
                                      fd_compartido, 0);
    
    // Inicializar índice de salida
    compartir->salida = 0;

    printf("=== CONSUMIDOR INICIADO ===\n");
    
    // Consumir 10 elementos
    for (int i = 1; i <= 10; i++) {
        // Esperar si el buffer está vacío (decrementar 'lleno')
        sem_wait(lleno);
        
        // SECCIÓN CRÍTICA: extraer elemento
        int item = compartir->bus[compartir->salida];
        printf("Consumidor: Consume %d (posición %d)\n", item, compartir->salida);
        
        // Avanzar índice circular
        compartir->salida = (compartir->salida + 1) % BUFFER;
        
        // Señalar que hay un espacio libre (incrementar 'vacio')
        sem_post(vacio);
        
        sleep(2);  // Simular tiempo de consumo
    }

    printf("=== CONSUMIDOR FINALIZADO ===\n");

    // Liberar recursos
    munmap(compartir, sizeof(compartir_datos));
    close(fd_compartido);
    sem_close(lleno);
    sem_unlink("/lleno");
    shm_unlink("/memoria_compartida");
    
    return 0;
}