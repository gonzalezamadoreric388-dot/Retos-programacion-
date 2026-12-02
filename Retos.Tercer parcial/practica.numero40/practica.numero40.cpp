// UPT Universidad Politécnica de Tulancingo.
//Programación Estructurada.
//Arturo Negrete Medellín. 
//Eric González Amador. 

#include <stdio.h>
#include <string.h>
#include <ctype.h> //Librería necesaria para usar tolower()

int main() {
    char texto[101];
    char espejo[101];
    char respuesta;
    int j;

    printf("Introduce un texto: ");

    // Leemos el texto 
    fgets(texto, sizeof(texto), stdin);
    texto[strcspn(texto, "\n")] = '\0';

    // Creamos la cadena espejo inicial
    for (j = 0; texto[j] != '\0'; j++) {
        if (texto[j] == ' ') {
            espejo[j] = ' ';
        }
        else {
            espejo[j] = '_';
        }
    }
    espejo[j] = '\0';

    //Ciclo principal del codigo
    while (strcmp(texto, espejo) != 0) {
        printf("\nPalabra/Frase actual: %s\n", espejo);
        printf("Captura un caracter: ");

        // Espacio antes de %c para ignorar saltos de línea anteriores
        scanf_s(" %c", &respuesta, (unsigned int)sizeof(respuesta));

        // Modificacion principal para procesar mayusculas
        for (int i = 0; texto[i] != '\0'; i++) {
            if (tolower(texto[i]) == tolower(respuesta)) {
                espejo[i] = texto[i];
            }
        }
    }

    // Mensaje de victoria
    printf("\n*** Felicidades, Ganaste ***\n");
    printf("La frase era: %s\n", texto);

    return 0;
}