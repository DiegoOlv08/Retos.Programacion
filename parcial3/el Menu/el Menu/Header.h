/*
 * Nombre:   Diego Alejandro Olvera Lira
 * Carrera:  Ingeniería en Sistemas Electrónicos
 * Escuela:  Universidad Politécnica de Tulancingo
 * Materia:  (completa aquí)
 * Archivo:  conMenu.h - Limpiar pantalla, menú y sangría
 * Fecha:    (completa aquí)
 */

#pragma once

#include <stdio.h>
#include <stdlib.h>   /* necesaria para system() */

 /* Espacios que se usan para sangrar los textos en pantalla */
static const char* sangria = "        ";

/* Función para limpiar la pantalla */
void clrscr() {
    system("@cls||clear");
}

/* Muestra el menú principal */
void elMenu() {
    clrscr();
    printf("\n\n\n");
    printf("%s*****************************\n", sangria);
    printf("%s*                           *\n", sangria);
    printf("%s*   1. Suma                 *\n", sangria);
    printf("%s*   2. Resta                *\n", sangria);
    printf("%s*   3. Multiplicacion       *\n", sangria);
    printf("%s*   4. Division             *\n", sangria);
    printf("%s*   5. Division entera      *\n", sangria);
    printf("%s*   6. Residuo              *\n", sangria);
    printf("%s*   0. Finaliza             *\n", sangria);
    printf("%s*                           *\n", sangria);
    printf("%s*****************************\n\n", sangria);
}
