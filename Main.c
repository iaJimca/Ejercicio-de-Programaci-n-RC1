#include <stdio.h>
#include <string.h>
#include "Validaciones.h"

int main() {

    char nombres[MAX][50];
    float tiempos[MAX];
    float recursos[MAX];

    int opcion;
    int n = 0;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Ingresar producto\n");
        printf("2. Calcular produccion\n");
        printf("3. Buscar producto\n");
        printf("4. Editar producto\n");
        printf("5. Eliminar producto\n");
        printf("6. Salir\n");
        printf("Accion a realizar -> ");
        scanf("%d", &opcion);
        limpiarBuffer();

        switch(opcion) {

            case 1:
                ingresarProducto(nombres, tiempos, recursos, &n);
                break;

            case 2:
                calcularProduccion(nombres, tiempos, recursos, n);
                break;

            case 3: {
                char nombre[50];
                printf("Buscar: ");
                fgets(nombre, 50, stdin);
                nombre[strcspn(nombre, "\n")] = '\0';

                int pos = buscarProducto(nombres, n, nombre);


                if (pos != -1) {
                    printf("\n--- PRODUCTO ENCONTRADO ---\n");
                    printf("Nombre: %s\n", nombres[pos]);
                    printf("Tiempo por unidad: %.2f\n", tiempos[pos]);
                    printf("Recursos por unidad: %.2f\n", recursos[pos]);
                } else {
                    printf("No existe\n");
                }
                break;
            }

            case 4:
                editarProducto(nombres, tiempos, recursos, n);
                break;

            case 5:
                eliminarProducto(nombres, tiempos, recursos, &n);
                break;

            case 6:
                printf("Saliendo...\n");
                break;

            default:
                printf("Opcion invalida\n");
        }

    } while (opcion != 6);

    return 0;
}