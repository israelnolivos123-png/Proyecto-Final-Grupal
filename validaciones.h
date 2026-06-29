#ifndef VALIDACIONES_H
#define VALIDACIONES_H

int validarEntero(int valor, int min, int max);
int validarDecimal(float valor, float min, float max);

void leerEnteroValido(char mensaje[], int min, int max, int *resultados);

void leerDecimalValidado(char mensaje[], float min, float max, float *resultado);

#endif
