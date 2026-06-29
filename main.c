#include <stdio.h>
#include "funciones.h"
#include "validaciones.h"

int main(void)
{
    Zona zonas[NUM_ZONAS];
    Clima clima;
    int opcion;

    inicializarZonas(zonas, NUM_ZONAS);
    inicializarClima(&clima);

    do {
        mostrarMenu();
        leerEnteroValido("Seleccione una opcion: ", 1, 8, &opcion);

        switch (opcion) {
            case 1:
                ingresarDatosActuales(zonas, NUM_ZONAS);
                break;
            case 2:
                ingresarDatosHistoricos(zonas, NUM_ZONAS);
                break;
            case 3:
                calcularPromedios(zonas, NUM_ZONAS);
                break;
            case 4:
                predecirContaminacion(zonas, NUM_ZONAS, &clima);
                break;
            case 5:
                mostrarAlertas(zonas, NUM_ZONAS);
                break;
            case 6:
                mostrarRecomendaciones(zonas, NUM_ZONAS);
                break;
            case 7:
                exportarReporte(zonas, NUM_ZONAS, &clima);
                break;
            case 8:
                printf("Gracias por usar el sistema. Hasta luego.\n");
                break;
            default:
                printf("Opcion no valida.\n");
                break;
        }
    } while (opcion != 8);

    return 0;
}
