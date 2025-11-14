#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "productos.h"

int cargarProductos(struct Producto **productos) {
    FILE *f = fopen("productos.txt", "r");
    if (!f) {
        printf("No se pudo abrir productos.txt\n");
        return 0;
    }

    int count = 0;
    char linea[200];

    // Contar líneas para saber cuantos productos hay y guardar esa cantidad de memoria luego
    while (fgets(linea, sizeof(linea), f))
        count++;
    rewind(f);

    *productos = malloc(count * sizeof(struct Producto));
    if (!*productos) {
        printf("Error de memoria\n");
        fclose(f);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        fscanf(f, "%[^,],%[^,],%d,%f,%f\n",
               (*productos)[i].codigo,
               (*productos)[i].nombre,
               &(*productos)[i].cantidad,
               &(*productos)[i].costo,
               &(*productos)[i].precio);
    }

    fclose(f);
    return count;
}

void mostrarProductos(struct Producto *productos, int total) {
    printf("\n--- INVENTARIO ---\n");
    for (int i = 0; i < total; i++) {
        printf("%s - %s - Cant: %d - Precio: %.2f\n",
               productos[i].codigo,
               productos[i].nombre,
               productos[i].cantidad,
               productos[i].precio);
    }
}

void registrarVenta(struct Producto *productos, int total) {
    FILE *fVentas = fopen("ventas.txt", "a+");
    if (!fVentas) {
        printf("No se pudo abrir ventas.txt\n");
        return;
    }
    rewind(fVentas);
    int numFactura = 1;
    char linea[200];
    while (fgets(linea, sizeof(linea), fVentas))
        numFactura++;
    rewind(fVentas);

    char codigo[10];
    int cantidad;
    char fecha[11];
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(fecha, sizeof(fecha), "%Y-%m-%d", tm);

    printf("\nFecha: %s | Factura N° %d\n", fecha, numFactura);

    while (1) {
        printf("\nIngrese código de producto (o 0 para terminar): ");
        scanf("%s", codigo);
        if (strcmp(codigo, "0") == 0) break;

        int encontrado = 0;
        for (int i = 0; i < total; i++) {
            if (strcmp(productos[i].codigo, codigo) == 0) {
                encontrado = 1;
                printf("Cantidad a vender: ");
                scanf("%d", &cantidad);

                if (cantidad > productos[i].cantidad) {
                    printf("No hay suficiente inventario.\n");
                } else {
                    float totalVenta = cantidad * productos[i].precio;
                    printf("Venta registrada: %s x%d = $%.2f\n",
                           productos[i].nombre, cantidad, totalVenta);

                    productos[i].cantidad -= cantidad;
                    fprintf(fVentas, "%d,%s,%s,%d,%.2f,%.2f,%s\n",
                            numFactura,
                            productos[i].codigo,
                            productos[i].nombre,
                            cantidad,
                            productos[i].costo,
                            productos[i].precio,
                            fecha);
                }
                break;
            }
        }
        

        if (!encontrado) printf("Producto no encontrado.\n");
    }

    fclose(fVentas);

    // Actualizar archivo de productos
    FILE *fProd = fopen("productos.txt", "w");
    for (int i = 0; i < total; i++) {
        fprintf(fProd, "%s,%s,%d,%.2f,%.2f\n",
                productos[i].codigo,
                productos[i].nombre,
                productos[i].cantidad,
                productos[i].costo,
                productos[i].precio);
    }
    fclose(fProd);
}