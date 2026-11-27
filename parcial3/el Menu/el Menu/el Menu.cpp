//Diego Alejandro Olvera Lira
//UPT Programacion Estructurada
//Arturo Negrete
//El Menu

#include <stdio.h>
#include "conMenu.h"

 /* Prototipos */
int leerEntero(int* n);
void capturaValores(int* a, int* b);
void pausar();
int Suma(int a, int b);
int Resta(int a, int b);
int Multiplicacion(int a, int b);
float Division(int a, int b);
int DivisionEntera(int a, int b);
int Residuo(int a, int b);

int main() {
	int valor1 = 0, valor2 = 0;
	int opcion = 0;

	do {
		elMenu();
		printf("%sIngrese una opcion: ", sangria);
		if (!leerEntero(&opcion)) {
			opcion = -1;   /* no escribió un número */
		}

		if (opcion >= 1 && opcion <= 6) {
			capturaValores(&valor1, &valor2);
			printf("\n");

			if (opcion >= 4 && valor2 == 0) {
				/* Las opciones 4, 5 y 6 dividen: no se puede entre cero */
				printf("%sError: Division por cero no permitida.\n", sangria);
			}
			else {
				switch (opcion) {
				case 1:
					printf("%sEl resultado de la suma es: %d\n", sangria, Suma(valor1, valor2));
					break;
				case 2:
					printf("%sEl resultado de la resta es: %d\n", sangria, Resta(valor1, valor2));
					break;
				case 3:
					printf("%sEl resultado de la multiplicacion es: %d\n", sangria, Multiplicacion(valor1, valor2));
					break;
				case 4:
					printf("%sEl resultado de la division real es: %.2f\n", sangria, Division(valor1, valor2));
					break;
				case 5:
					printf("%sEl resultado de la division entera es: %d\n", sangria, DivisionEntera(valor1, valor2));
					break;
				case 6:
					printf("%sEl residuo de la division entera es: %d\n", sangria, Residuo(valor1, valor2));
					break;
				}
			}
			pausar();
		}
		else if (opcion != 0) {
			printf("\n%sOpcion no valida.\n", sangria);
			pausar();
		}
	} while (opcion != 0);

	clrscr();
	return 0;
}

/* Lee un entero y limpia lo que quedó en el búfer.
   Regresa 1 si se pudo leer un número, 0 si no. */
int leerEntero(int* n) {
	int ok = scanf_s("%d", n);
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {}
	return ok;
}

void capturaValores(int* a, int* b) {
	printf("%sIngrese el primer valor: ", sangria);
	if (!leerEntero(a)) *a = 0;
	printf("%sIngrese el segundo valor: ", sangria);
	if (!leerEntero(b)) *b = 0;
}

void pausar() {
	printf("\n%sPresione Enter para continuar...", sangria);
	getchar();
}

int Suma(int a, int b) {
	return a + b;
}

int Resta(int a, int b) {
	return a - b;
}

int Multiplicacion(int a, int b) {
	return a * b;
}

float Division(int a, int b) {
	if (b == 0) {
		printf("%sError: Division por cero no permitida.\n", sangria);
		return 0.0f; // Retorna 0.0 en caso de división por cero
	}
	return (float)a / (float)b;
}

int DivisionEntera(int a, int b) {
	if (b == 0) {
		printf("%sError: Division por cero no permitida.\n", sangria);
		return 0; // Retorna 0 en caso de división por cero
	}
	return a / b;
}

int Residuo(int a, int b) {
	if (b == 0) {
		printf("%sError: Division por cero no permitida.\n", sangria);
		return 0; // Retorna 0 en caso de división por cero
	}
	return a % b;
}