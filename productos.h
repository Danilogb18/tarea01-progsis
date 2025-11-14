#ifndef PRODUCTOS_H
#define PRODUCTOS_H

struct Producto {
    char codigo[10];
    char nombre[50];
    int cantidad;
    float costo;
    float precio;
};

int cargarProductos(struct Producto **productos);
void mostrarProductos(struct Producto *productos, int total);
void registrarVenta(struct Producto *productos, int total);

#endif