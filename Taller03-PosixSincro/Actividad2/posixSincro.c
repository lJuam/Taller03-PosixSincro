/*
 * Archivo: posixSincro.c
 * Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
 * Fecha: 12 de noviembre 2025
 * Materia: Sistemas Operativos
 * 
 * Funcionamiento:
 * - 10 hilos productores generan líneas de texto
 * - 1 hilo spooler imprime las líneas en orden
 * - Mutex para proteger acceso a variables compartidas
 * - Variables de condición para sincronización
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_BUFFERS 10

/* Variables globales compartidas */
char buf[MAX_BUFFERS][100];       // Buffer de líneas de texto
int buffer_index;                  // Índice para insertar
int buffer_print_index;            // Índice para imprimir

/* Mecanismos de sincronización */
pthread_mutex_t buf_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t buf_cond = PTHREAD_COND_INITIALIZER;    // Para productores
pthread_cond_t spool_cond = PTHREAD_COND_INITIALIZER;  // Para spooler

int buffers_available = MAX_BUFFERS;  // Espacios disponibles
int lines_to_print = 0;                // Líneas pendientes de imprimir

/* Prototipos de funciones */
void *producer(void *arg);
void *spooler(void *arg);

int main(int argc, char **argv) {
    pthread_t tid_producer[10], tid_spooler;
    int i, r;

    printf("=== SISTEMA DE SINCRONIZACIÓN CON PTHREADS ===\n");
    printf("Creando 10 hilos productores y 1 hilo spooler\n\n");

    // Inicializar índices
    buffer_index = buffer_print_index = 0;
    
    // Crear hilo spooler (impresora)
    if ((r = pthread_create(&tid_spooler, NULL, spooler, NULL)) != 0) {
        fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
        exit(1);
    }
    
    // Crear 10 hilos productores
    int thread_no[10];
    for (i = 0; i < 10; i++) {
        thread_no[i] = i;
        if ((r = pthread_create(&tid_producer[i], NULL, producer, 
                                (void *)&thread_no[i])) != 0) {
            fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
            exit(1);
        }
    }
    
    // Esperar a que todos los productores terminen
    for (i = 0; i < 10; i++) {
        if ((r = pthread_join(tid_producer[i], NULL)) == -1) {
            fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
            exit(1);
        }
    }
    
    // Esperar a que el spooler termine de imprimir todo
    while (lines_to_print) sleep(1);
    
    // Cancelar hilo spooler
    if ((r = pthread_cancel(tid_spooler)) != 0) {
        fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
        exit(1);
    }

    printf("\n=== SISTEMA FINALIZADO ===\n");
    exit(0);
}

/**
 * Función ejecutada por cada hilo productor
 * - Genera 10 líneas de texto
 * - Espera si no hay buffers disponibles
 * - Señala al spooler cuando hay líneas listas
 */
void *producer(void *arg) {
    int i, r;
    int my_id = *((int *)arg);
    int count = 0;

    for (i = 0; i < 10; i++) {
        // Bloquear mutex para acceder a variables compartidas
        if ((r = pthread_mutex_lock(&buf_mutex)) != 0) {
            fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
            exit(1);
        }
        
        // Esperar si no hay buffers disponibles
        while (!buffers_available) 
            pthread_cond_wait(&buf_cond, &buf_mutex);

        // SECCIÓN CRÍTICA: escribir en buffer
        int j = buffer_index;
        buffer_index++;
        if (buffer_index == MAX_BUFFERS)
            buffer_index = 0;
        buffers_available--;

        sprintf(buf[j], "Thread %d: %d\n", my_id, ++count);
        lines_to_print++;

        // Señalar al spooler que hay líneas para imprimir
        pthread_cond_signal(&spool_cond);

        // Liberar mutex
        if ((r = pthread_mutex_unlock(&buf_mutex)) != 0) {
            fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
            exit(1);
        }
        
        sleep(1);  // Simular trabajo
    }
    
    return NULL;
}

/**
 * Función ejecutada por el hilo spooler (impresora)
 * - Imprime líneas del buffer en orden
 * - Espera si no hay líneas para imprimir
 * - Señala a productores cuando hay buffers disponibles
 */
void *spooler(void *arg) {
    int r;

    while (1) {  
        // Bloquear mutex
        if ((r = pthread_mutex_lock(&buf_mutex)) != 0) {
            fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
            exit(1);
        }
        
        // Esperar si no hay líneas para imprimir
        while (!lines_to_print) 
            pthread_cond_wait(&spool_cond, &buf_mutex);

        // SECCIÓN CRÍTICA: imprimir línea
        printf("%s", buf[buffer_print_index]);
        lines_to_print--;

        buffer_print_index++;
        if (buffer_print_index == MAX_BUFFERS)
            buffer_print_index = 0;

        buffers_available++;
        
        // Señalar a productores que hay buffers disponibles
        pthread_cond_signal(&buf_cond);

        // Liberar mutex
        if ((r = pthread_mutex_unlock(&buf_mutex)) != 0) {
            fprintf(stderr, "Error = %d (%s)\n", r, strerror(r)); 
            exit(1);
        }
    }
    
    return NULL;
}