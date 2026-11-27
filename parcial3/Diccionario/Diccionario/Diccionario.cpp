//Diego Alejandro Olvera Lira
//UPT Programacion Estructurada
//Arturo Negrete
//Diccionario

#include "conPalabras.h"

int main() {
	clrscr();
	setTerminalLanguage();
	srand((unsigned int)time(NULL));

	// El archivo del diccionario debe estar en la carpeta del proyecto
	const char* ruta = "diccionario.csv";
	long max = fLineas(ruta);

	if (max <= 0) {
		printf("No se pudieron leer lineas del archivo o esta vacio.\n");
		return 1;
	}

	int limite = rand() % max;   // numero de linea elegido al azar
	char linea[50];
	int byte;

	printf("El numero de lineas del archivo es: %ld\n", max);

	FILE* archivo = NULL;
	errno_t result = fopen_s(&archivo, ruta, "r");
	if (result != 0 || archivo == NULL) {
		printf("Error al abrir el archivo.\n");
		return 1;
	}

	int apunte = 0;   // cuenta en que linea va
	while (fgets(linea, sizeof(linea), archivo) != NULL) {
		if (apunte == limite) {
			printf("La palabra leida es: %s\n", linea);
			printf(" : ");
			// Muestra el codigo numerico de cada caracter (asi se ve como se guardan los acentos)
			for (byte = 0; linea[byte] != '\0'; byte++) {
				printf("%d,", (unsigned char)linea[byte]);
			}
			printf("\n");
			break;
		}
		apunte++;
	}

	fclose(archivo);
	return 0;
}