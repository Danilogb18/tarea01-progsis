#include <stdio.h>
#include <stdlib.h>
#include "usuarios.h"
#include "productos.h"

int main() {
    struct Usuario *usuarios = NULL;
    struct Producto *productos = NULL;
    int totalUsuarios = 0, totalProductos = 0;

    // Cargar usuarios
    FILE *f = fopen("vendedores.txt", "r");
    if (!f) {
        printf("No se pudo abrir vendedores.txt\n");
        return 1;
    }

    char linea[200];
    while (fgets(linea, sizeof(linea), f))
        totalUsuarios++;
    rewind(f);

    usuarios = malloc(totalUsuarios * sizeof(struct Usuario));
    for (int i = 0; i < totalUsuarios; i++) {
        fscanf(f, "%[^,],%[^,],%[^\n]\n",
               usuarios[i].usuario,
               usuarios[i].clave,
               usuarios[i].nombre);
    }
    fclose(f);

    if (!verificarUsuario(usuarios, totalUsuarios)) {
        free(usuarios);
        return 0;
    }

    totalProductos = cargarProductos(&productos);
    if (totalProductos == 0) {
        free(usuarios);
        return 0;
    }

    mostrarProductos(productos, totalProductos);
    registrarVenta(productos, totalProductos);

    free(usuarios);
    free(productos);
    return 0;
}