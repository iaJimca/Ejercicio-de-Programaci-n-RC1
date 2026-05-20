#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX 5

void limpiarBuffer();
int esNombreValido(char nombre[]);
void pedirNombre(char nombre[]);

void ingresarProducto(char nombres[][50], float tiempos[], float recursos[], int *n);
void calcularProduccion(char nombres[][50], float tiempos[], float recursos[], int n);
int buscarProducto(char nombres[][50], int n, char buscado[]);
void editarProducto(char nombres[][50], float tiempos[], float recursos[], int n);
void eliminarProducto(char nombres[][50], float tiempos[], float recursos[], int *n);

#endif