/*
 * Nombre:   Diego Alejandro Olvera Lira
 * Carrera:  Ingeniería en Sistemas Electrónicos
 * Escuela:  Universidad Politécnica de Tulancingo
 * Materia:  (completa aquí)
 * Archivo:  monitos.h - Encabezado del trabajo 4
 * Fecha:    (completa aquí)
 */

#ifndef MONITOS_H
#define MONITOS_H

#define MAX_MONITOS 7     /* tamaño máximo de la lista de monitos */
#define MAX_LINEAS  11    /* líneas que tiene cada monito */

 /* "Molde" de la estructura */
typedef struct monito {
    char* arreglo[MAX_LINEAS];   /* apuntadores a cada línea del dibujo */
    int elementos;               /* cuántas líneas tiene este monito */
} Monito;

/* Lee el archivo y llena la lista de monitos.
   Regresa cuántos monitos leyó, o un número negativo si hubo error. */
int leerMonitos(const char* nombreArchivo, Monito* lista[]);

/* Muestra en pantalla los monitos, uno por uno, esperando un Enter entre cada uno. */
void desplegarMonitos(Monito* lista[], int cantidad);

/* Libera la memoria de cada línea y de cada monito. */
void liberarMonitos(Monito* lista[], int cantidad);

#endif#pragma once
