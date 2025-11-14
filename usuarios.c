#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"

int verificarUsuario(struct Usuario *usuarios, int total) {
    char user[30], pass[30];
    int intentos = 0;

    while (intentos < 3) {
        printf("Usuario: ");
        scanf("%s", user);
        printf("Clave: ");
        scanf("%s", pass);

        for (int i = 0; i < total; i++) {
            if (strcmp(user, usuarios[i].usuario) == 0 && strcmp(pass, usuarios[i].clave) == 0) {
                printf("Bienvenido %s!\n", usuarios[i].nombre);
                return 1;
            }
        }
        printf("Usuario o clave incorrectos. Intento %d/3\n", intentos + 1);
        intentos++;
    }

    printf("Demasiados intentos fallidos.\n");
    return 0;
}