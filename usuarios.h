#ifndef USUARIOS_H
#define USUARIOS_H

struct Usuario {
    char usuario[30];
    char clave[30];
    char nombre[50];
};

int verificarUsuario(struct Usuario *usuarios, int total);

#endif