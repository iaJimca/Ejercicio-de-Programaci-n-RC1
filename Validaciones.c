#include <stdio.h>
#include <string.h>
#include "Validaciones.h"

void limpiarBuffer() {
    while (getchar() != '\n');
}

int esNombreValido(char nombre[]) {
    int i = 0;
    if (nombre[0] == '\0') return 0;

    while (nombre[i] != '\0') {
        if (!(
            (nombre[i] >= 'A' && nombre[i] <= 'Z') ||
            (nombre[i] >= 'a' && nombre[i] <= 'z') ||
            nombre[i] == ' '
        )) {
            return 0;
        }
        i++;
    }
    return 1;
}

void pedirNombre(char nombre[]) {
    do {
        printf("Nombre: ");
        fgets(nombre, 50, stdin);
        nombre[strcspn(nombre, "\n")] = '\0';

        if (!esNombreValido(nombre)) {
            printf("Nombre invalido\n");
        }

    } while (!esNombreValido(nombre));
}

void ingresarProducto(char nombres[][50], float tiempos[], float recursos[], int *n) {

    if (*n >= MAX) {
        printf("Limite alcanzado\n");
        return;
    }

    printf("\n--- NUEVO PRODUCTO ---\n");

    pedirNombre(nombres[*n]);

    printf("Tiempo por unidad(en horas): ");
    scanf("%f", &tiempos[*n]);

    printf("Recursos por unidad: ");
    scanf("%f", &recursos[*n]);

    limpiarBuffer();

    (*n)++;
}

void calcularProduccion(char nombres[][50], float tiempos[], float recursos[], int n) {
    char nombre[50];
    int cantidad;
    float plazo, recursosDisp;

    printf("Nombre del producto: ");
    fgets(nombre, 50, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    int pos = buscarProducto(nombres, n, nombre);

    if (pos == -1) {
        printf("Producto no encontrado\n");
        return;
    }

    printf("Cantidad a producir: ");
    scanf("%d", &cantidad);

    printf("Plazo limite de entrega(en horas): ");
    scanf("%f", &plazo);

    printf("Recursos disponibles: ");
    scanf("%f", &recursosDisp);

    limpiarBuffer();

    float tiempoTotal = cantidad * tiempos[pos];
    float recursosTotal = cantidad * recursos[pos];

    printf("\nTiempo total: %.2f\n", tiempoTotal);
    printf("Recursos necesarios: %.2f\n", recursosTotal);

    if (tiempoTotal <= plazo && recursosTotal <= recursosDisp) {
        printf("SI se puede cumplir\n");
    } else {
        printf("NO se puede cumplir\n");
    }
}

int buscarProducto(char nombres[][50], int n, char buscado[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(nombres[i], buscado) == 0) {
            return i;
        }
    }
    return -1;
}

void editarProducto(char nombres[][50], float tiempos[], float recursos[], int n) {
    char nombre[50];

    printf("Producto a editar: ");
    fgets(nombre, 50, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    int pos = buscarProducto(nombres, n, nombre);

    if (pos == -1) {
        printf("No encontrado\n");
        return;
    }

    printf("Nuevo nombre:\n");
    pedirNombre(nombres[pos]);

    printf("Nuevo tiempo: ");
    scanf("%f", &tiempos[pos]);

    printf("Nuevos recursos: ");
    scanf("%f", &recursos[pos]);

    limpiarBuffer();
}

void eliminarProducto(char nombres[][50], float tiempos[], float recursos[], int *n) {
    char nombre[50];

    printf("Producto a eliminar: ");
    fgets(nombre, 50, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    int pos = buscarProducto(nombres, *n, nombre);

    if (pos == -1) {
        printf("No encontrado\n");
        return;
    }

    for (int i = pos; i < *n - 1; i++) {
        strcpy(nombres[i], nombres[i + 1]);
        tiempos[i] = tiempos[i + 1];
        recursos[i] = recursos[i + 1];
    }

    (*n)--;

    printf("Producto eliminado\n");
}