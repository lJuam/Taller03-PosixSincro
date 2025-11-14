# 🔄 Taller 03 - Sincronización con Semáforos POSIX y Pthreads

[![C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![POSIX](https://img.shields.io/badge/Standard-POSIX-green.svg)](https://en.wikipedia.org/wiki/POSIX)
[![License](https://img.shields.io/badge/License-Academic-yellow.svg)]()

## 📚 Información del Curso

- **Universidad:** Pontificia Universidad Javeriana
- **Facultad:** Ingeniería - Departamento de Ingeniería de Sistemas
- **Materia:** Sistemas Operativos
- **Profesor:** Dr. John Corredor
- **Fecha:** Noviembre 2025

## 👥 Autores

- **Juan Pablo Sánchez** - sanchez.jp@javeriana.edu.co
- **Juan David Garzón Ballen** - jd.garzonb@javeriana.edu.co

---

## 📖 Descripción

Este proyecto implementa dos mecanismos fundamentales de sincronización en sistemas POSIX:

1. **Actividad 1:** Problema Productor-Consumidor con **Semáforos Named**
2. **Actividad 2:** Sistema Multi-hilo con **Pthreads, Mutex y Variables de Condición**

### 🎯 Objetivos

- Implementar sincronización entre procesos usando semáforos POSIX con nombre
- Desarrollar sincronización entre hilos con mutex y variables de condición
- Comprender y prevenir race conditions, deadlocks y starvation
- Comparar diferentes mecanismos de sincronización

---

## 🗂️ Estructura del Proyecto

```
Taller03-PosixSincro/
├── README.md                  # Este archivo
├── Makefile                   # Makefile principal
├── docs/
│   └── tallerposix.pdf       # Informe completo en PDF
├── Actividad1/               # Productor-Consumidor
│   ├── Makefile
│   ├── shared.h              # Definiciones compartidas
│   ├── producer.c            # Proceso productor
│   └── consumer.c            # Proceso consumidor
└── Actividad2/               # Sincronización Pthreads
    ├── Makefile
    └── posixSincro.c         # Sistema productor-spooler
```

---

## 🔧 Requisitos del Sistema

### Software Necesario

```bash
- GCC (GNU Compiler Collection) >= 7.0
- GNU Make >= 4.0
- Sistema Operativo POSIX (Linux, macOS, WSL)
- Soporte para POSIX threads y semáforos
```

### Verificar Instalación

```bash
# Verificar GCC
gcc --version

# Verificar Make
make --version

# Verificar soporte POSIX
getconf _POSIX_VERSION
```

---

## 🚀 Compilación

### Compilar Todo el Proyecto

```bash
# Compilar ambas actividades
make

# O compilar individualmente
make actividad1
make actividad2
```

### Compilar por Actividad

```bash
# Solo Actividad 1
cd Actividad1
make

# Solo Actividad 2
cd Actividad2
make
```

---

## ▶️ Ejecución

### Actividad 1: Productor-Consumidor

```bash
cd Actividad1

# IMPORTANTE: Ejecutar productor primero
./producer &

# Luego ejecutar consumidor (en 2-3 segundos)
./consumer
```

#### Salida Esperada

```
=== PRODUCTOR INICIADO ===
Productor: Produce 1 (posición 0)
Productor: Produce 2 (posición 1)
...
=== CONSUMIDOR INICIADO ===
Consumidor: Consume 1 (posición 0)
Consumidor: Consume 2 (posición 1)
...
```

---

### Actividad 2: Sistema Multi-hilo

```bash
cd Actividad2

# Ejecutar directamente
./posixSincro
```

#### Salida Esperada

```
=== SISTEMA DE SINCRONIZACIÓN CON PTHREADS ===
Creando 10 hilos productores y 1 hilo spooler

Thread 0: 1
Thread 1: 1
Thread 2: 1
...
Thread 9: 10
=== SISTEMA FINALIZADO ===
```

---

## 🧹 Limpieza

```bash
# Limpiar archivos compilados
make clean

# Limpiar desde la raíz (ambas actividades)
cd ..
make clean
```

---

## 📊 Actividad 1: Productor-Consumidor

### Conceptos Implementados

- **Semáforos Named POSIX** (`sem_open`, `sem_wait`, `sem_post`)
- **Memoria compartida** (`shm_open`, `mmap`)
- **Buffer circular** de tamaño 10
- **Sincronización entre procesos independientes**

### Semáforos Utilizados

| Semáforo | Valor Inicial | Propósito |
|----------|---------------|-----------|
| `/vacio` | 10 | Controla espacios vacíos disponibles |
| `/lleno` | 0 | Controla espacios ocupados |

### Flujo de Sincronización

```
PRODUCTOR                    CONSUMIDOR
    |                            |
sem_wait(vacio) ------>    sem_wait(lleno)
    |                            |
[Produce elemento]         [Consume elemento]
    |                            |
sem_post(lleno) <------    sem_post(vacio)
```

---

## 🧵 Actividad 2: Sincronización Pthreads

### Conceptos Implementados

- **10 hilos productores** generando líneas de texto
- **1 hilo spooler** imprimiendo líneas en orden FIFO
- **Mutex** para exclusión mutua
- **Variables de condición** para sincronización eficiente

### Mecanismos de Sincronización

```c
pthread_mutex_t buf_mutex;       // Protege variables compartidas
pthread_cond_t buf_cond;         // Señala buffers disponibles
pthread_cond_t spool_cond;       // Señala líneas para imprimir
```

### Ventajas sobre Busy Waiting

❌ **Busy Waiting (ineficiente):**
```c
while (!condition) {
    // Consume CPU constantemente
}
```

✅ **Variables de Condición (eficiente):**
```c
while (!condition) {
    pthread_cond_wait(&cond, &mutex);
    // Bloquea el hilo, libera CPU
}
```

---

## 🔍 Comparación de Mecanismos

| Característica | Semáforos Named | Mutex + Cond Vars |
|----------------|-----------------|-------------------|
| **Ámbito** | Entre procesos | Entre hilos |
| **Memoria** | Compartida explícita | Compartida implícita |
| **Complejidad** | Más simple | Más control fino |
| **Persistencia** | Persiste en sistema | Solo durante ejecución |
| **Rendimiento** | Syscalls (más lento) | Userspace (más rápido) |
| **Uso típico** | IPC simple | Sincronización compleja |

---

## 🐛 Problemas Comunes y Soluciones

### 1. Error: "Address already in use"

**Problema:** Semáforos o memoria compartida de ejecución anterior

```bash
# Limpiar semáforos
rm /dev/shm/sem.vacio /dev/shm/sem.lleno

# Limpiar memoria compartida
rm /dev/shm/memoria_compartida
```

### 2. Consumidor falla al iniciar

**Solución:** Siempre ejecutar productor primero

```bash
./producer &    # & ejecuta en background
sleep 2         # Espera 2 segundos
./consumer
```

### 3. Deadlock en compilación

**Problema:** Orden incorrecto de flags de enlace

```bash
# ❌ Incorrecto
gcc -lpthread producer.c -o producer

# ✅ Correcto
gcc producer.c -o producer -lpthread -lrt
```

---

## 📚 Conceptos Clave

### Race Condition
Resultado depende del orden no determinista de ejecución de hilos/procesos.

### Deadlock
Dos o más procesos esperan indefinidamente por recursos del otro.

### Starvation
Un proceso nunca obtiene acceso al recurso compartido.

### Sección Crítica
Código que accede a recursos compartidos y debe ejecutarse atómicamente.

### Spurious Wakeup
Despertar de `pthread_cond_wait()` sin que se haya señalado la condición. Por eso usamos `while` en lugar de `if`.

---

## 📄 Documentación Completa

El informe completo en PDF con análisis detallado, diagramas y conclusiones está disponible en:

```
docs/tallerposix.pdf
```

### Contenido del Informe

1. Introducción y conceptos teóricos
2. Actividad 1: Implementación y análisis
3. Actividad 2: Implementación y análisis
4. Comparación de mecanismos
5. Problemas comunes y soluciones
6. Conclusiones y aplicaciones

---

## 🎓 Aplicaciones en el Mundo Real

- **Sistemas Operativos:** Gestión de procesos, scheduling
- **Bases de Datos:** Control de concurrencia, transacciones
- **Servidores Web:** Manejo de peticiones simultáneas
- **Multimedia:** Sincronización audio/video
- **Sistemas Embebidos:** Coordinación de tareas en tiempo real
- **Computación Paralela:** Sincronización GPU/CPU

---

## 📜 Licencia

Este proyecto es con fines académicos para el curso de Sistemas Operativos de la Pontificia Universidad Javeriana.

---

## 📧 Contacto

Para preguntas o comentarios sobre este proyecto:

- Juan Pablo Sánchez: sanchez.jp@javeriana.edu.co
- Juan David Garzón: jd.garzonb@javeriana.edu.co

---

**⭐ Si este proyecto te fue útil, considera darle una estrella en GitHub**

---

*Última actualización: Noviembre 2025*
