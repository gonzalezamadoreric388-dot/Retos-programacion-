 // UPT Universidad politécnica de Tulancingo.
//Programación Estructurada.
//Arturo Negrete Medellín. 
//Eric González Amador.
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FASES 7
#define LINEAS_POR_FASE 16
#define MAX_LINEA 128

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void esperarEnter() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void mostrarBienvenida() {
    limpiarPantalla();
    printf("============================================================\n");
    printf("                  JUEGO DEL AHORCADO\n");
    printf("============================================================\n\n");
    printf("  A continuacion se muestran las fases del ahorcado.\n\n");
    printf("  Presione ENTER para continuar...");
    fflush(stdout);
    esperarEnter();
}

int cargarFases(const char* nombreArchivo, char fases[MAX_FASES][LINEAS_POR_FASE][MAX_LINEA]) {
    FILE* archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        return 0;
    }

    char buffer[MAX_LINEA];
    int faseActual = 0;
    int lineaActual = 0;

    while (faseActual < MAX_FASES && fgets(buffer, sizeof(buffer), archivo) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strcmp(buffer, "---") == 0) {
            while (lineaActual < LINEAS_POR_FASE) {
                fases[faseActual][lineaActual][0] = '\0';
                lineaActual++;
            }
            faseActual++;
            lineaActual = 0;
        }
        else if (lineaActual < LINEAS_POR_FASE) {
            strcpy(fases[faseActual][lineaActual], buffer);
            lineaActual++;
        }
    }

    while (faseActual < MAX_FASES) {
        while (lineaActual < LINEAS_POR_FASE) {
            fases[faseActual][lineaActual][0] = '\0';
            lineaActual++;
        }
        faseActual++;
        lineaActual = 0;
    }

    fclose(archivo);
    return 1;
}

void desplegarFases(char fases[MAX_FASES][LINEAS_POR_FASE][MAX_LINEA]) {
    for (int f = 0; f < MAX_FASES; f++) {
        limpiarPantalla();
        for (int i = 0; i < LINEAS_POR_FASE; i++) {
            printf("%s\n", fases[f][i]);
        }
        printf("\nPresione ENTER para ver la siguiente fase...");
        fflush(stdout);
        esperarEnter();
    }
}

int main() {
    char fases[MAX_FASES][LINEAS_POR_FASE][MAX_LINEA];
    if (!cargarFases("fases.txt", fases)) {
        printf("No se pudo abrir fases.txt\n");
        return 1;
    }

    mostrarBienvenida();
    desplegarFases(fases);

    return 0;
}
