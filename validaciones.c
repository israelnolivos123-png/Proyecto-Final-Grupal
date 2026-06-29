#include <stdio.h>
#include "validaciones.h"

int validarEntero(int valor, int min, int max){
    if (valor >= min && valor <= max)
    {
        return 1;
    }
    else{
        return 0;
    }
}

int validarDecimal(float valor, float min, float max){
    if (valor > min && valor < max)
    {
        return 1;
    }
    else{
        return 0;
    }
}
void leerEnteroValido (char mensaje[], int min, int max, int *resultado){
    int valor;

    do
    {
        printf("%s", mensaje);
        scanf("%d", &valor);
        if (validarEntero(valor, min, max) == 0)
        {
            printf("Error: dato fuera de rango, intente de nuevo\n");
        }
        

    } while (validarEntero(valor, min, max) == 0);

    *resultado= valor;
    
}
void leerDecimalValidado(char mensaje[], float min, float max, float *resultado)
{
    float valor;

    do
    {
        printf("%s", mensaje);
        scanf("%f", &valor);

        if (validarDecimal(valor, min, max) == 0)
        {
            printf("Error: dato fuera de rango, intente de nuevo\n");
        }

    } while (validarDecimal(valor, min, max) == 0);

    *resultado = valor;
}
