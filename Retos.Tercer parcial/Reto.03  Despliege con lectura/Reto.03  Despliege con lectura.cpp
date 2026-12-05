// UPT Universidad politécnica de Tulancingo.
//Programación Estructurada.
//Arturo Negrete Medellín. 
//Eric González Amador.
#include "despliegue.h"

int main(void) {
    char* fases[MAX_FASES] = { NULL };

    int totalFases = CargarFasesDesdeArchivo("fases.txt", fases);
    if (totalFases <= 0) {
        return 1;
    }

    MostrarYDesplegarFases(fases, totalFases);

    return 0;
}
