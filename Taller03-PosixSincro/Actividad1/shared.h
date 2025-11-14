/*
 * Archivo: shared.h
 * Descripción: Cabecera compartida para sincronización productor-consumidor
 * Autores: Juan Pablo Sánchez y Juan David Garzón Ballen
 * Fecha: 12 de noviembre 2025
 * Materia: Sistemas Operativos
 */

#ifndef SHARED_H
#define SHARED_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>

/* Definiciones globales */
#define BUFFER 10  // Tamaño del buffer circular

/* Nombres de los semáforos */
#define SEM_VACIO "/vacio"
#define SEM_LLENO "/lleno"

/* Nombre de la memoria compartida */
#define SHM_NAME "/memoria_compartida"

/**
 * Estructura para compartir datos entre productor y consumidor
 * - bus: buffer circular para almacenar elementos
 * - entrada: índice donde el productor inserta elementos
 * - salida: índice donde el consumidor extrae elementos
 */
typedef struct {
    int bus[BUFFER];    // Buffer circular
    int entrada;        // Índice de inserción (productor)
    int salida;         // Índice de extracción (consumidor)
} compartir_datos;

#endif // SHARED_H
