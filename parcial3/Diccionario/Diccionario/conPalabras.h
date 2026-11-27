//Diego Alejandro Olvera Lira
//UPT Programacion Estructurada
//Arturo Negrete
//conPalabras.h
#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>   // necesaria para SetConsoleOutputCP y SetConsoleCP

// Funcion para limpiar la pantalla
void clrscr() {
	system("@cls||clear");
}

// Configura la consola para que muestre bien los acentos y la ñ (UTF-8)
void setTerminalLanguage() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	setlocale(LC_ALL, "");
}

// Cuenta cuantas lineas tiene un archivo.
// Regresa -1 si no se pudo abrir y 0 si esta vacio.
long fLineas(const char* ruta) {
	FILE* f = NULL;
	if (fopen_s(&f, ruta, "r") != 0 || f == NULL) {
		return -1;
	}

	long total = 0;
	int c;
	int ultimo = '\n';   // ultimo caracter leido
	while ((c = fgetc(f)) != EOF) {
		if (c == '\n') {
			total++;
		}
		ultimo = c;
	}
	if (ultimo != '\n') {
		total++;   // la ultima linea no termina con salto de linea
	}

	fclose(f);
	return total;
}
