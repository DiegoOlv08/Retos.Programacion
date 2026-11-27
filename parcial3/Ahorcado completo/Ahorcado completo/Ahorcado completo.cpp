//Diego Alejandro Olvera Lira
//UPT Programacion Estructurada
//Arturo Negrete
//Ahorcado completo

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "ahorcado.h"

 /* ---------------------------------------------------------------
    Pantalla
    --------------------------------------------------------------- */
void clrscr()
{
    system("@cls||clear");
}

/* ---------------------------------------------------------------
   Monitos
   --------------------------------------------------------------- */

   /* Lee el archivo y guarda cada monito (11 líneas) en la lista.
      Regresa cuántos monitos leyó, o un número negativo si hay error. */
int leerMonitos(const char* nombreArchivo, Monito* lista[])
{
    FILE* archivo;
    char linea[100];
    char* apunte;
    Monito* aptMonito = NULL;
    int cntdr = 0;

    if (fopen_s(&archivo, nombreArchivo, "r") != 0) {
        printf("Error: No se pudo abrir %s. Verifica que exista.\n", nombreArchivo);
        return -1;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {

        apunte = (char*)malloc(strlen(linea) + 1);
        if (apunte == NULL) {
            printf("Error: No se pudo asignar memoria para la linea.\n");
            fclose(archivo);
            return -2;
        }
        strcpy_s(apunte, strlen(linea) + 1, linea);

        /* Si no hay monito actual o ya está lleno, se crea uno nuevo */
        if (aptMonito == NULL || aptMonito->elementos >= MAX_LINEAS) {
            if (cntdr >= MAX_MONITOS) {
                free(apunte);
                continue;
            }
            aptMonito = (Monito*)malloc(sizeof(Monito));
            if (aptMonito == NULL) {
                printf("Error: No se pudo asignar memoria para el monito.\n");
                free(apunte);
                fclose(archivo);
                return -2;
            }
            aptMonito->elementos = 0;
            lista[cntdr] = aptMonito;
            cntdr++;
        }

        aptMonito->arreglo[aptMonito->elementos] = apunte;
        aptMonito->elementos++;
    }

    fclose(archivo);
    return cntdr;
}

/* Muestra un solo monito */
void desplegarMonito(Monito* m)
{
    for (int j = 0; j < m->elementos; j++) {
        printf("    %s", m->arreglo[j]);
    }
    printf("\n");
}

/* Libera primero cada línea y luego cada monito */
void liberarMonitos(Monito* lista[], int cantidad)
{
    for (int i = 0; i < cantidad; i++) {
        for (int j = 0; j < lista[i]->elementos; j++) {
            free(lista[i]->arreglo[j]);
        }
        free(lista[i]);
        lista[i] = NULL;
    }
}

/* ---------------------------------------------------------------
   Diccionario
   --------------------------------------------------------------- */

   /* Convierte la palabra a minúsculas y le quita los acentos y la ñ.
      Funciona si el archivo está en UTF-8 o en ANSI.
      Regresa 1 si la palabra sirve (solo letras a-z, entre MIN y MAX letras),
      y 0 si hay que descartarla (espacios, números, muy corta, etc.). */
int normalizarPalabra(char* palabra)
{
    unsigned char* s = (unsigned char*)palabra;
    char resultado[MAX_LETRAS + 1];
    int j = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c = s[i];
        char letra = 0;

        if (c == 0xC3 && s[i + 1] != '\0') {
            /* UTF-8: las letras con acento ocupan 2 bytes (0xC3 y otro) */
            unsigned char d = s[i + 1];
            i++;
            switch (d) {
            case 0xA1: case 0x81: letra = 'a'; break;                      /* á Á */
            case 0xA9: case 0x89: letra = 'e'; break;                      /* é É */
            case 0xAD: case 0x8D: letra = 'i'; break;                      /* í Í */
            case 0xB3: case 0x93: letra = 'o'; break;                      /* ó Ó */
            case 0xBA: case 0x9A: case 0xBC: case 0x9C: letra = 'u'; break; /* ú Ú ü Ü */
            case 0xB1: case 0x91: letra = 'n'; break;                      /* ñ Ñ */
            default: return 0;
            }
        }
        else if (c == 0xE1) letra = 'a';       /* ANSI: á */
        else if (c == 0xE9) letra = 'e';       /* é */
        else if (c == 0xED) letra = 'i';       /* í */
        else if (c == 0xF3) letra = 'o';       /* ó */
        else if (c == 0xFA || c == 0xFC) letra = 'u';   /* ú ü */
        else if (c == 0xF1) letra = 'n';       /* ñ */
        else if (c >= 'A' && c <= 'Z') letra = (char)(c - 'A' + 'a');
        else if (c >= 'a' && c <= 'z') letra = (char)c;
        else return 0;   /* espacio, número, símbolo... no sirve */

        if (j >= MAX_LETRAS) return 0;   /* muy larga */
        resultado[j++] = letra;
    }

    if (j < MIN_LETRAS) return 0;        /* muy corta */

    memcpy(palabra, resultado, j);
    palabra[j] = '\0';
    return 1;
}

/* Lee el diccionario y guarda las palabras válidas en un arreglo dinámico.
   Regresa el arreglo (o NULL si falla) y deja en *total cuántas guardó. */
char** leerDiccionario(const char* nombreArchivo, int* total)
{
    FILE* archivo;
    char linea[100];
    char** palabras = NULL;
    *total = 0;

    if (fopen_s(&archivo, nombreArchivo, "r") != 0) {
        printf("Error: No se pudo abrir %s. Verifica que exista.\n", nombreArchivo);
        return NULL;
    }

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        linea[strcspn(linea, "\r\n")] = '\0';   /* quitar el salto de línea */

        /* Los títulos de categoría empiezan con mayúscula (Gente, Verbos...) */
        if (linea[0] >= 'A' && linea[0] <= 'Z') continue;

        if (!normalizarPalabra(linea)) continue;

        char* palabra = (char*)malloc(strlen(linea) + 1);
        if (palabra == NULL) break;
        strcpy_s(palabra, strlen(linea) + 1, linea);

        char** temp = (char**)realloc(palabras, (*total + 1) * sizeof(char*));
        if (temp == NULL) {
            free(palabra);
            break;
        }
        palabras = temp;
        palabras[*total] = palabra;
        (*total)++;
    }

    fclose(archivo);
    return palabras;
}

/* Libera cada palabra y luego el arreglo */
void liberarDiccionario(char** palabras, int total)
{
    for (int i = 0; i < total; i++) {
        free(palabras[i]);
    }
    free(palabras);
}

/* ---------------------------------------------------------------
   El juego
   --------------------------------------------------------------- */
void jugar(const char* palabra, Monito* lista[])
{
    int largo = (int)strlen(palabra);
    char adivinada[MAX_LETRAS + 1];   /* lo que el jugador va descubriendo */
    char usadas[27];                  /* letras que ya probó */
    char entrada[100];
    char mensaje[60] = "";
    int numUsadas = 0, errores = 0, aciertos = 0;

    for (int i = 0; i < largo; i++) adivinada[i] = '_';
    adivinada[largo] = '\0';

    while (errores < MAX_ERRORES && aciertos < largo) {
        clrscr();
        printf("\n    ===== AHORCADO =====\n\n");
        desplegarMonito(lista[errores]);   /* el monito depende de los errores */

        printf("    Palabra: ");
        for (int i = 0; i < largo; i++) printf("%c ", adivinada[i]);

        printf("\n\n    Letras usadas: ");
        for (int i = 0; i < numUsadas; i++) printf("%c ", usadas[i]);

        printf("\n    Errores: %d de %d\n", errores, MAX_ERRORES);

        if (mensaje[0] != '\0') {
            printf("\n    %s\n", mensaje);
            mensaje[0] = '\0';
        }

        printf("\n    Ingresa una letra: ");
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) return;

        char letra = (char)tolower((unsigned char)entrada[0]);

        if (letra < 'a' || letra > 'z') {
            strcpy_s(mensaje, sizeof(mensaje), "Escribe una letra de la a a la z.");
            continue;
        }

        /* Revisar si ya la había usado */
        int repetida = 0;
        for (int i = 0; i < numUsadas; i++) {
            if (usadas[i] == letra) repetida = 1;
        }
        if (repetida) {
            strcpy_s(mensaje, sizeof(mensaje), "Esa letra ya la usaste.");
            continue;
        }
        usadas[numUsadas++] = letra;

        /* Buscar la letra en la palabra (búsqueda de caracteres) */
        int encontrada = 0;
        for (int i = 0; i < largo; i++) {
            if (palabra[i] == letra) {
                adivinada[i] = letra;
                aciertos++;
                encontrada = 1;
            }
        }
        if (!encontrada) errores++;
    }

    /* Pantalla final */
    clrscr();
    printf("\n    ===== AHORCADO =====\n\n");
    desplegarMonito(lista[errores]);

    if (aciertos == largo) {
        printf("    Ganaste! La palabra era: %s\n", palabra);
    }
    else {
        printf("    Perdiste. La palabra era: %s\n", palabra);
    }
}

/* ---------------------------------------------------------------
   Programa principal
   --------------------------------------------------------------- */
int main()
{
    Monito* lista[MAX_MONITOS];
    char respuesta[100];
    int total = 0;

    /* 1. Leer los monitos */
    int cntdr = leerMonitos("ahorcado2.txt", lista);
    if (cntdr < 0) {
        return 1;
    }
    if (cntdr < MAX_MONITOS) {
        printf("Error: se necesitan %d monitos y solo se leyeron %d.\n", MAX_MONITOS, cntdr);
        liberarMonitos(lista, cntdr);
        return 1;
    }

    /* 2. Leer el diccionario */
    char** palabras = leerDiccionario("diccionario.csv", &total);
    if (palabras == NULL || total == 0) {
        printf("Error: no hay palabras validas en el diccionario.\n");
        liberarMonitos(lista, cntdr);
        return 1;
    }

    /* 3. Jugar, y repetir mientras el jugador quiera */
    srand((unsigned int)time(NULL));
    do {
        int elegida = rand() % total;   /* palabra al azar */
        jugar(palabras[elegida], lista);

        printf("\n    Jugar otra vez? (s/n): ");
        if (fgets(respuesta, sizeof(respuesta), stdin) == NULL) break;
    } while (respuesta[0] == 's' || respuesta[0] == 'S');

    /* 4. Liberar la memoria */
    liberarDiccionario(palabras, total);
    liberarMonitos(lista, cntdr);

    return 0;
}