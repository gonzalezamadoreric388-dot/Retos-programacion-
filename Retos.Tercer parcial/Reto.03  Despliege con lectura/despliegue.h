#ifndef DESPLIEGUE_H
#define DESPLIEGUE_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FASES 7
#define TAM_BUFFER_ARCHIVO 4096

static inline void LimpiarTerminal(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static inline int CargarFasesDesdeArchivo(const char* nombreArchivo, char* fases[MAX_FASES]) {
    FILE* archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo '%s'.\n", nombreArchivo);
        printf("Asegurate de que esta en la misma carpeta que el programa.\n");
        return -1;
    }

    char contenido[TAM_BUFFER_ARCHIVO];
    size_t bytesLeidos = fread(contenido, 1, sizeof(contenido) - 1, archivo);
    contenido[bytesLeidos] = '\0';
    fclose(archivo);

    int totalFases = 0;
    char* ptr = strstr(contenido, "FASE ");

    while (ptr != NULL && totalFases < MAX_FASES) {
        char* siguientePtr = strstr(ptr + 5, "FASE ");
        size_t longitudFase = (siguientePtr != NULL)
            ? (size_t)(siguientePtr - ptr)
            : strlen(ptr);

        char* bloque = (char*)malloc(longitudFase + 1);
        if (bloque == NULL) {
            return -1;
        }

        memcpy(bloque, ptr, longitudFase);
        bloque[longitudFase] = '\0';
        fases[totalFases] = bloque;
        totalFases++;

        ptr = siguientePtr;
    }

    return totalFases;
}

static inline void MostrarYDesplegarFases(char* fases[MAX_FASES], int totalFases) {
    LimpiarTerminal();
    printf("============================================================\n");
    printf("                  JUEGO DEL AHORCADO\n");
    printf("============================================================\n\n");
    printf("  A continuacion se muestran las fases del ahorcado.\n\n");
    printf("  Presione ENTER para continuar...");
    fflush(stdout);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    for (int i = 0; i < totalFases; i++) {
        LimpiarTerminal();
        printf("%s\n", fases[i]);
        printf("\nPresione ENTER para continuar...");
        fflush(stdout);
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    for (int i = 0; i < totalFases; i++) {
        free(fases[i]);
        fases[i] = NULL;
    }
}

#endif