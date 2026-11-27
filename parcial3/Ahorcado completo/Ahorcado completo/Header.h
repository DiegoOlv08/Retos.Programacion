/*
 * Nombre:   Diego Alejandro Olvera Lira
 * Carrera:  Ingeniería en Sistemas Electrónicos
 * Escuela:  Universidad Politécnica de Tulancingo
 * Materia:  (completa aquí)
 * Archivo:  ahorcado.h - Encabezado del ahorcado completo
 * Fecha:    (completa aquí)
 */

#pragma once

#define MAX_MONITOS 7     /* monitos del ahorcado: del 0 errores al 6 errores */
#define MAX_LINEAS  11    /* líneas que tiene cada monito */
#define MAX_ERRORES 6     /* errores permitidos antes de perder */
#define MIN_LETRAS  4     /* palabras más cortas se descartan */
#define MAX_LETRAS  20    /* palabras más largas se descartan */

 /* "Molde" de la estructura */
typedef struct monito {
    char* arreglo[MAX_LINEAS];   /* apuntadores a cada línea del dibujo */
    int elementos;               /* cuántas líneas tiene este monito */
} Monito;

/* Limpia la pantalla */
void clrscr();

/* Monitos: leer del archivo, mostrar uno y liberar la memoria */
int  leerMonitos(const char* nombreArchivo, Monito* lista[]);
void desplegarMonito(Monito* m);
void liberarMonitos(Monito* lista[], int cantidad);

/* Diccionario: leer las palabras válidas y liberar la memoria */
int   normalizarPalabra(char* palabra);
char** leerDiccionario(const char* nombreArchivo, int* total);
void  liberarDiccionario(char** palabras, int total);

/* Una partida completa con la palabra elegida */
void jugar(const char* palabra, Monito* lista[]);#pragma once
