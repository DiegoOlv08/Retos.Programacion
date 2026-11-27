//Diego Alejandro Olvera Lira
//UPT Programacion Estructurada
//Arturo Negrete
//Despliegue de monitos en main

#include <stdio.h>
#include <stdlib.h>

#define NUM_MONITOS 7    /* cuántos monitos hay */
#define NUM_LINEAS  11   /* líneas que tiene cada monito */

int main()
{
    /* Los 7 monitos del ahorcado escritos directamente en el código.
       Cada monito tiene 11 líneas. La barra invertida se escribe doble (\\). */
    const char* monitos[NUM_MONITOS][NUM_LINEAS] = {
        /* Monito 1: horca vacía */
        {
          "  +-----------+", "  |           |", "  |",
          "  |", "  |", "  |",
          "  |", "  |", "  |",
          "  |", "===================="
        },

        /* Monito 2: cabeza */
        {
          "  +-----------+", "  |           |", "  |         .---.",
          "  |         |o o|", "  |          \\=/", "  |",
          "  |", "  |", "  |",
          "  |", "===================="
        },

        /* Monito 3: torso */
        {
          "  +-----------+", "  |           |", "  |         .---.",
          "  |         |o o|", "  |          \\=/", "  |           Y",
          "  |           :", "  |         [_|_]", "  |",
          "  |", "===================="
        },

        /* Monito 4: un brazo */
        {
          "  +-----------+", "  |           |", "  |         .---.",
          "  |         |o o|", "  |          \\=/", "  |        /  Y",
          "  |       /   :", "  |         [_|_]", "  |",
          "  |", "===================="
        },

        /* Monito 5: los dos brazos */
        {
          "  +-----------+", "  |           |", "  |         .---.",
          "  |         |o o|", "  |          \\=/", "  |        /  Y  \\",
          "  |       /   :   \\", "  |         [_|_]", "  |",
          "  |", "===================="
        },

        /* Monito 6: una pierna */
        {
          "  +-----------+", "  |           |", "  |         .---.",
          "  |         |o o|", "  |          \\=/", "  |        /  Y  \\",
          "  |       /   :   \\", "  |         [_|_]", "  |          |",
          "  |         _|", "===================="
        },

        /* Monito 7: ahorcado completo */
        {
          "  +-----------+", "  |           |", "  |         .---.",
          "  |         |x x|", "  |          \\=/", "  |        /  Y  \\",
          "  |       /   :   \\", "  |         [_|_]", "  |          | |",
          "  |         _| |_", "===================="
        }
    };

    /* Desplegar los monitos uno por uno */
    for (int i = 0; i < NUM_MONITOS; i++) {
        system("cls");   /* limpiar la pantalla */
        printf("\n--- Monito %d ---\n\n", i + 1);

        for (int j = 0; j < NUM_LINEAS; j++) {
            printf("%s\n", monitos[i][j]);
        }

        printf("\n-------------------\n");
        printf("Presiona Enter para continuar...");
        getchar();   /* esperar Enter antes de pasar al siguiente monito */
    }

    return 0;
}