#ifndef FUNCIONES_H
#define FUNCIONES_H

#define NUM_ZONAS 5
#define DIAS_HISTORICO 30

/* Limites aceptables usados para datos actuales, promedios y predicciones. */
#define LIMITE_CO2 600.0f
#define LIMITE_SO2 75.0f
#define LIMITE_NO2 100.0f
#define LIMITE_PM25 35.0f

/* Rangos de lectura. Se amplian 0.01 porque validaciones.c usa comparacion estricta. */
#define MIN_CO2 -0.01f
#define MAX_CO2 1000.01f
#define MIN_SO2 -0.01f
#define MAX_SO2 500.01f
#define MIN_NO2 -0.01f
#define MAX_NO2 500.01f
#define MIN_PM25 -0.01f
#define MAX_PM25 300.01f
#define MIN_TEMPERATURA -10.01f
#define MAX_TEMPERATURA 50.01f
#define MIN_VIENTO -0.01f
#define MAX_VIENTO 150.01f
#define MIN_HUMEDAD -0.01f
#define MAX_HUMEDAD 100.01f

typedef struct {
    char nombre[50];
    float co2Actual;
    float so2Actual;
    float no2Actual;
    float pm25Actual;
    float historicoCO2[DIAS_HISTORICO];
    float historicoSO2[DIAS_HISTORICO];
    float historicoNO2[DIAS_HISTORICO];
    float historicoPM25[DIAS_HISTORICO];
    float promedioCO2;
    float promedioSO2;
    float promedioNO2;
    float promedioPM25;
    float prediccionCO2;
    float prediccionSO2;
    float prediccionNO2;
    float prediccionPM25;
    int datosActualesIngresados;
    int datosHistoricosIngresados;
    int promediosCalculados;
    int prediccionesCalculadas;
} Zona;

typedef struct {
    float temperatura;
    float viento;
    float humedad;
    int datosIngresados;
} Clima;

void inicializarZonas(Zona zonas[], int cantidad);
void inicializarClima(Clima *clima);
void mostrarMenu(void);
void ingresarDatosActuales(Zona zonas[], int cantidad);
void ingresarDatosHistoricos(Zona zonas[], int cantidad);
void ingresarClima(Clima *clima);
void calcularPromedios(Zona zonas[], int cantidad);
void predecirContaminacion(Zona zonas[], int cantidad, Clima *clima);
void mostrarAlertas(Zona zonas[], int cantidad);
void mostrarRecomendaciones(Zona zonas[], int cantidad);
void exportarReporte(Zona zonas[], int cantidad, Clima *clima);
void mostrarEstadoActual(Zona zonas[], int cantidad);

#endif
