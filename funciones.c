#include <stdio.h>
#include <string.h>
#include "funciones.h"
#include "validaciones.h"

static void mostrarLinea(void);
static void mostrarEstadoContaminante(char nombre[], float valor, float limite);
static int excedeAlgunLimiteActual(Zona *zona);
static int excedeAlgunLimitePredicho(Zona *zona);
static float calcularPromedioSimple(float datos[]);
static float calcularPromedioPonderado(float datos[]);
static float ajustarPorClima(float valor, char contaminante[], Clima *clima);
static void escribirEstadoArchivo(FILE *archivo, char contaminante[], float valor, float limite);
static void escribirRecomendacionesZona(FILE *archivo, Zona *zona);
static void mostrarRecomendacionesZona(Zona *zona);

void inicializarZonas(Zona zonas[], int cantidad)
{
    char nombres[NUM_ZONAS][50] = {
        "Centro",
        "Norte",
        "Sur",
        "Este",
        "Oeste"
    };

    int i, j;

    for (i = 0; i < cantidad; i++) {
        strcpy(zonas[i].nombre, nombres[i]);
        zonas[i].co2Actual = 0.0f;
        zonas[i].so2Actual = 0.0f;
        zonas[i].no2Actual = 0.0f;
        zonas[i].pm25Actual = 0.0f;
        zonas[i].promedioCO2 = 0.0f;
        zonas[i].promedioSO2 = 0.0f;
        zonas[i].promedioNO2 = 0.0f;
        zonas[i].promedioPM25 = 0.0f;
        zonas[i].prediccionCO2 = 0.0f;
        zonas[i].prediccionSO2 = 0.0f;
        zonas[i].prediccionNO2 = 0.0f;
        zonas[i].prediccionPM25 = 0.0f;
        zonas[i].datosActualesIngresados = 0;
        zonas[i].datosHistoricosIngresados = 0;
        zonas[i].promediosCalculados = 0;
        zonas[i].prediccionesCalculadas = 0;

        for (j = 0; j < DIAS_HISTORICO; j++) {
            zonas[i].historicoCO2[j] = 0.0f;
            zonas[i].historicoSO2[j] = 0.0f;
            zonas[i].historicoNO2[j] = 0.0f;
            zonas[i].historicoPM25[j] = 0.0f;
        }
    }
}

void inicializarClima(Clima *clima)
{
    clima->temperatura = 0.0f;
    clima->viento = 0.0f;
    clima->humedad = 0.0f;
    clima->datosIngresados = 0;
}

void mostrarMenu(void)
{
    mostrarLinea();
    printf("SISTEMA DE MONITOREO DE CONTAMINACION\n");
    mostrarLinea();
    printf("1. Ingresar datos actuales de contaminacion\n");
    printf("2. Ingresar datos historicos de los ultimos 30 dias\n");
    printf("3. Calcular promedios historicos\n");
    printf("4. Predecir contaminacion para las proximas 24 horas\n");
    printf("5. Mostrar alertas preventivas\n");
    printf("6. Mostrar recomendaciones\n");
    printf("7. Exportar reporte a archivo\n");
    printf("8. Salir\n");
    mostrarLinea();
}

void ingresarDatosActuales(Zona zonas[], int cantidad)
{
    int i;

    mostrarLinea();
    printf("INGRESO DE DATOS ACTUALES\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        printf("\nZona: %s\n", zonas[i].nombre);
        leerDecimalValidado("CO2 actual (0 a 1000): ", MIN_CO2, MAX_CO2, &zonas[i].co2Actual);
        leerDecimalValidado("SO2 actual (0 a 500): ", MIN_SO2, MAX_SO2, &zonas[i].so2Actual);
        leerDecimalValidado("NO2 actual (0 a 500): ", MIN_NO2, MAX_NO2, &zonas[i].no2Actual);
        leerDecimalValidado("PM2.5 actual (0 a 300): ", MIN_PM25, MAX_PM25, &zonas[i].pm25Actual);
        zonas[i].datosActualesIngresados = 1;
    }

    printf("\nDatos actuales registrados correctamente.\n");
    mostrarEstadoActual(zonas, cantidad);
}

void ingresarDatosHistoricos(Zona zonas[], int cantidad)
{
    int i, dia;

    mostrarLinea();
    printf("INGRESO DE DATOS HISTORICOS\n");
    printf("Dia 1 = hace 30 dias, Dia 30 = dia mas reciente.\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        printf("\nZona: %s\n", zonas[i].nombre);

        for (dia = 0; dia < DIAS_HISTORICO; dia++) {
            printf("\nDia %d\n", dia + 1);
            leerDecimalValidado("CO2 (0 a 1000): ", MIN_CO2, MAX_CO2, &zonas[i].historicoCO2[dia]);
            leerDecimalValidado("SO2 (0 a 500): ", MIN_SO2, MAX_SO2, &zonas[i].historicoSO2[dia]);
            leerDecimalValidado("NO2 (0 a 500): ", MIN_NO2, MAX_NO2, &zonas[i].historicoNO2[dia]);
            leerDecimalValidado("PM2.5 (0 a 300): ", MIN_PM25, MAX_PM25, &zonas[i].historicoPM25[dia]);
        }

        zonas[i].datosHistoricosIngresados = 1;
        zonas[i].promediosCalculados = 0;
        zonas[i].prediccionesCalculadas = 0;
    }

    printf("\nDatos historicos registrados correctamente.\n");
}

void ingresarClima(Clima *clima)
{
    mostrarLinea();
    printf("INGRESO DE FACTORES CLIMATICOS ACTUALES\n");
    mostrarLinea();
    leerDecimalValidado("Temperatura actual (-10 a 50): ", MIN_TEMPERATURA, MAX_TEMPERATURA, &clima->temperatura);
    leerDecimalValidado("Velocidad del viento (0 a 150): ", MIN_VIENTO, MAX_VIENTO, &clima->viento);
    leerDecimalValidado("Humedad (0 a 100): ", MIN_HUMEDAD, MAX_HUMEDAD, &clima->humedad);
    clima->datosIngresados = 1;
}

void calcularPromedios(Zona zonas[], int cantidad)
{
    int i;

    mostrarLinea();
    printf("PROMEDIOS HISTORICOS DE 30 DIAS\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        if (zonas[i].datosHistoricosIngresados == 0) {
            printf("\nZona %s: no tiene datos historicos ingresados.\n", zonas[i].nombre);
            continue;
        }

        zonas[i].promedioCO2 = calcularPromedioSimple(zonas[i].historicoCO2);
        zonas[i].promedioSO2 = calcularPromedioSimple(zonas[i].historicoSO2);
        zonas[i].promedioNO2 = calcularPromedioSimple(zonas[i].historicoNO2);
        zonas[i].promedioPM25 = calcularPromedioSimple(zonas[i].historicoPM25);
        zonas[i].promediosCalculados = 1;

        printf("\nZona: %s\n", zonas[i].nombre);
        mostrarEstadoContaminante("CO2 promedio", zonas[i].promedioCO2, LIMITE_CO2);
        mostrarEstadoContaminante("SO2 promedio", zonas[i].promedioSO2, LIMITE_SO2);
        mostrarEstadoContaminante("NO2 promedio", zonas[i].promedioNO2, LIMITE_NO2);
        mostrarEstadoContaminante("PM2.5 promedio", zonas[i].promedioPM25, LIMITE_PM25);
    }
}

void predecirContaminacion(Zona zonas[], int cantidad, Clima *clima)
{
    int i;
    float baseCO2, baseSO2, baseNO2, basePM25;

    ingresarClima(clima);

    mostrarLinea();
    printf("PREDICCION PARA LAS PROXIMAS 24 HORAS\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        if (zonas[i].datosHistoricosIngresados == 0) {
            printf("\nZona %s: no se puede predecir sin datos historicos.\n", zonas[i].nombre);
            continue;
        }

        baseCO2 = calcularPromedioPonderado(zonas[i].historicoCO2);
        baseSO2 = calcularPromedioPonderado(zonas[i].historicoSO2);
        baseNO2 = calcularPromedioPonderado(zonas[i].historicoNO2);
        basePM25 = calcularPromedioPonderado(zonas[i].historicoPM25);

        if (zonas[i].datosActualesIngresados == 1) {
            baseCO2 = (baseCO2 * 0.70f) + (zonas[i].co2Actual * 0.30f);
            baseSO2 = (baseSO2 * 0.70f) + (zonas[i].so2Actual * 0.30f);
            baseNO2 = (baseNO2 * 0.70f) + (zonas[i].no2Actual * 0.30f);
            basePM25 = (basePM25 * 0.70f) + (zonas[i].pm25Actual * 0.30f);
        }

        zonas[i].prediccionCO2 = ajustarPorClima(baseCO2, "CO2", clima);
        zonas[i].prediccionSO2 = ajustarPorClima(baseSO2, "SO2", clima);
        zonas[i].prediccionNO2 = ajustarPorClima(baseNO2, "NO2", clima);
        zonas[i].prediccionPM25 = ajustarPorClima(basePM25, "PM25", clima);
        zonas[i].prediccionesCalculadas = 1;

        printf("\nZona: %s\n", zonas[i].nombre);
        mostrarEstadoContaminante("CO2 previsto", zonas[i].prediccionCO2, LIMITE_CO2);
        mostrarEstadoContaminante("SO2 previsto", zonas[i].prediccionSO2, LIMITE_SO2);
        mostrarEstadoContaminante("NO2 previsto", zonas[i].prediccionNO2, LIMITE_NO2);
        mostrarEstadoContaminante("PM2.5 previsto", zonas[i].prediccionPM25, LIMITE_PM25);
    }
}

void mostrarAlertas(Zona zonas[], int cantidad)
{
    int i;
    int hayAlertas = 0;

    mostrarLinea();
    printf("ALERTAS PREVENTIVAS\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        if (zonas[i].prediccionesCalculadas == 0) {
            printf("\nZona %s: prediccion no calculada.\n", zonas[i].nombre);
            continue;
        }

        if (zonas[i].prediccionCO2 > LIMITE_CO2) {
            printf("ALERTA: Zona %s - CO2 previsto %.2f supera %.2f\n", zonas[i].nombre, zonas[i].prediccionCO2, LIMITE_CO2);
            hayAlertas = 1;
        }
        if (zonas[i].prediccionSO2 > LIMITE_SO2) {
            printf("ALERTA: Zona %s - SO2 previsto %.2f supera %.2f\n", zonas[i].nombre, zonas[i].prediccionSO2, LIMITE_SO2);
            hayAlertas = 1;
        }
        if (zonas[i].prediccionNO2 > LIMITE_NO2) {
            printf("ALERTA: Zona %s - NO2 previsto %.2f supera %.2f\n", zonas[i].nombre, zonas[i].prediccionNO2, LIMITE_NO2);
            hayAlertas = 1;
        }
        if (zonas[i].prediccionPM25 > LIMITE_PM25) {
            printf("ALERTA: Zona %s - PM2.5 previsto %.2f supera %.2f\n", zonas[i].nombre, zonas[i].prediccionPM25, LIMITE_PM25);
            hayAlertas = 1;
        }
    }

    if (hayAlertas == 0) {
        printf("No hay alertas preventivas con las predicciones disponibles.\n");
    }
}

void mostrarRecomendaciones(Zona zonas[], int cantidad)
{
    int i;
    int hayRiesgo = 0;

    mostrarLinea();
    printf("RECOMENDACIONES\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        if (excedeAlgunLimiteActual(&zonas[i]) || excedeAlgunLimitePredicho(&zonas[i])) {
            hayRiesgo = 1;
            mostrarRecomendacionesZona(&zonas[i]);
        }
    }

    if (hayRiesgo == 0) {
        printf("No se detectan excedencias actuales o previstas.\n");
        printf("- Mantener monitoreo diario y educacion ambiental comunitaria.\n");
        printf("- Promover transporte publico, caminatas y bicicletas cuando sea seguro.\n");
        printf("- Fortalecer areas verdes y control preventivo de quemas.\n");
    }
}

void exportarReporte(Zona zonas[], int cantidad, Clima *clima)
{
    FILE *archivo;
    int i;

    archivo = fopen("reporte_contaminacion.txt", "w");

    if (archivo == NULL) {
        printf("No se pudo crear el archivo reporte_contaminacion.txt\n");
        return;
    }

    fprintf(archivo, "REPORTE DE CONTAMINACION\n");
    fprintf(archivo, "========================\n\n");

    fprintf(archivo, "Limites aceptables:\n");
    fprintf(archivo, "CO2: %.2f | SO2: %.2f | NO2: %.2f | PM2.5: %.2f\n\n",
            LIMITE_CO2, LIMITE_SO2, LIMITE_NO2, LIMITE_PM25);

    if (clima->datosIngresados) {
        fprintf(archivo, "Factores climaticos actuales:\n");
        fprintf(archivo, "Temperatura: %.2f\n", clima->temperatura);
        fprintf(archivo, "Viento: %.2f\n", clima->viento);
        fprintf(archivo, "Humedad: %.2f\n\n", clima->humedad);
    } else {
        fprintf(archivo, "Factores climaticos actuales: no ingresados.\n\n");
    }

    for (i = 0; i < cantidad; i++) {
        fprintf(archivo, "Zona: %s\n", zonas[i].nombre);
        fprintf(archivo, "------------------------\n");

        if (zonas[i].datosActualesIngresados) {
            fprintf(archivo, "Datos actuales:\n");
            escribirEstadoArchivo(archivo, "CO2", zonas[i].co2Actual, LIMITE_CO2);
            escribirEstadoArchivo(archivo, "SO2", zonas[i].so2Actual, LIMITE_SO2);
            escribirEstadoArchivo(archivo, "NO2", zonas[i].no2Actual, LIMITE_NO2);
            escribirEstadoArchivo(archivo, "PM2.5", zonas[i].pm25Actual, LIMITE_PM25);
        } else {
            fprintf(archivo, "Datos actuales: no ingresados.\n");
        }

        if (zonas[i].promediosCalculados) {
            fprintf(archivo, "\nPromedios historicos:\n");
            escribirEstadoArchivo(archivo, "CO2 promedio", zonas[i].promedioCO2, LIMITE_CO2);
            escribirEstadoArchivo(archivo, "SO2 promedio", zonas[i].promedioSO2, LIMITE_SO2);
            escribirEstadoArchivo(archivo, "NO2 promedio", zonas[i].promedioNO2, LIMITE_NO2);
            escribirEstadoArchivo(archivo, "PM2.5 promedio", zonas[i].promedioPM25, LIMITE_PM25);
        } else {
            fprintf(archivo, "\nPromedios historicos: no calculados.\n");
        }

        if (zonas[i].prediccionesCalculadas) {
            fprintf(archivo, "\nPredicciones para 24 horas:\n");
            escribirEstadoArchivo(archivo, "CO2 previsto", zonas[i].prediccionCO2, LIMITE_CO2);
            escribirEstadoArchivo(archivo, "SO2 previsto", zonas[i].prediccionSO2, LIMITE_SO2);
            escribirEstadoArchivo(archivo, "NO2 previsto", zonas[i].prediccionNO2, LIMITE_NO2);
            escribirEstadoArchivo(archivo, "PM2.5 previsto", zonas[i].prediccionPM25, LIMITE_PM25);
        } else {
            fprintf(archivo, "\nPredicciones: no calculadas.\n");
        }

        fprintf(archivo, "\nAlertas:\n");
        if (zonas[i].prediccionesCalculadas && excedeAlgunLimitePredicho(&zonas[i])) {
            if (zonas[i].prediccionCO2 > LIMITE_CO2) {
                fprintf(archivo, "- CO2 previsto %.2f supera %.2f\n", zonas[i].prediccionCO2, LIMITE_CO2);
            }
            if (zonas[i].prediccionSO2 > LIMITE_SO2) {
                fprintf(archivo, "- SO2 previsto %.2f supera %.2f\n", zonas[i].prediccionSO2, LIMITE_SO2);
            }
            if (zonas[i].prediccionNO2 > LIMITE_NO2) {
                fprintf(archivo, "- NO2 previsto %.2f supera %.2f\n", zonas[i].prediccionNO2, LIMITE_NO2);
            }
            if (zonas[i].prediccionPM25 > LIMITE_PM25) {
                fprintf(archivo, "- PM2.5 previsto %.2f supera %.2f\n", zonas[i].prediccionPM25, LIMITE_PM25);
            }
        } else {
            fprintf(archivo, "- No hay alertas preventivas registradas.\n");
        }

        fprintf(archivo, "\nRecomendaciones:\n");
        if (excedeAlgunLimiteActual(&zonas[i]) || excedeAlgunLimitePredicho(&zonas[i])) {
            escribirRecomendacionesZona(archivo, &zonas[i]);
        } else {
            fprintf(archivo, "- Mantener monitoreo diario y acciones preventivas.\n");
            fprintf(archivo, "- Promover transporte publico y cuidado de areas verdes.\n");
        }

        fprintf(archivo, "\n\n");
    }

    fclose(archivo);
    printf("Reporte exportado correctamente en reporte_contaminacion.txt\n");
}

void mostrarEstadoActual(Zona zonas[], int cantidad)
{
    int i;

    mostrarLinea();
    printf("MONITOREO DE CONTAMINACION ACTUAL\n");
    mostrarLinea();

    for (i = 0; i < cantidad; i++) {
        printf("\nZona: %s\n", zonas[i].nombre);

        if (zonas[i].datosActualesIngresados == 0) {
            printf("No hay datos actuales ingresados.\n");
            continue;
        }

        mostrarEstadoContaminante("CO2 actual", zonas[i].co2Actual, LIMITE_CO2);
        mostrarEstadoContaminante("SO2 actual", zonas[i].so2Actual, LIMITE_SO2);
        mostrarEstadoContaminante("NO2 actual", zonas[i].no2Actual, LIMITE_NO2);
        mostrarEstadoContaminante("PM2.5 actual", zonas[i].pm25Actual, LIMITE_PM25);
    }
}

static void mostrarLinea(void)
{
    printf("\n--------------------------------------------------\n");
}

static void mostrarEstadoContaminante(char nombre[], float valor, float limite)
{
    printf("%-18s: %8.2f | Limite: %8.2f | %s\n",
           nombre,
           valor,
           limite,
           valor > limite ? "EXCEDE EL LIMITE" : "Dentro del rango");
}

static int excedeAlgunLimiteActual(Zona *zona)
{
    if (zona->datosActualesIngresados == 0) {
        return 0;
    }

    return zona->co2Actual > LIMITE_CO2 ||
           zona->so2Actual > LIMITE_SO2 ||
           zona->no2Actual > LIMITE_NO2 ||
           zona->pm25Actual > LIMITE_PM25;
}

static int excedeAlgunLimitePredicho(Zona *zona)
{
    if (zona->prediccionesCalculadas == 0) {
        return 0;
    }

    return zona->prediccionCO2 > LIMITE_CO2 ||
           zona->prediccionSO2 > LIMITE_SO2 ||
           zona->prediccionNO2 > LIMITE_NO2 ||
           zona->prediccionPM25 > LIMITE_PM25;
}

static float calcularPromedioSimple(float datos[])
{
    int i;
    float suma = 0.0f;

    for (i = 0; i < DIAS_HISTORICO; i++) {
        suma += datos[i];
    }

    return suma / DIAS_HISTORICO;
}

static float calcularPromedioPonderado(float datos[])
{
    int i;
    float sumaPonderada = 0.0f;
    float sumaPesos = 0.0f;
    float peso;

    /* El dia 30 es el mas reciente, por eso recibe el peso mas alto. */
    for (i = 0; i < DIAS_HISTORICO; i++) {
        peso = (float)(i + 1);
        sumaPonderada += datos[i] * peso;
        sumaPesos += peso;
    }

    return sumaPonderada / sumaPesos;
}

static float ajustarPorClima(float valor, char contaminante[], Clima *clima)
{
    float ajuste = 1.0f;

    /* Modelo simple: poco viento concentra contaminantes y viento alto ayuda a dispersarlos. */
    if (clima->viento < 10.0f) {
        ajuste += 0.10f;
    } else if (clima->viento > 40.0f) {
        ajuste -= 0.05f;
    }

    if (clima->temperatura > 30.0f) {
        if (strcmp(contaminante, "CO2") == 0 || strcmp(contaminante, "NO2") == 0) {
            ajuste += 0.05f;
        } else if (strcmp(contaminante, "SO2") == 0) {
            ajuste += 0.03f;
        }
    }

    if (clima->humedad > 70.0f && strcmp(contaminante, "PM25") == 0) {
        ajuste += 0.08f;
    }

    return valor * ajuste;
}

static void escribirEstadoArchivo(FILE *archivo, char contaminante[], float valor, float limite)
{
    fprintf(archivo, "%-18s: %8.2f | Limite: %8.2f | %s\n",
            contaminante,
            valor,
            limite,
            valor > limite ? "EXCEDE EL LIMITE" : "Dentro del rango");
}

static void mostrarRecomendacionesZona(Zona *zona)
{
    printf("\nZona: %s\n", zona->nombre);

    if ((zona->datosActualesIngresados && (zona->co2Actual > LIMITE_CO2 || zona->no2Actual > LIMITE_NO2)) ||
        (zona->prediccionesCalculadas && (zona->prediccionCO2 > LIMITE_CO2 || zona->prediccionNO2 > LIMITE_NO2))) {
        printf("- Reducir el trafico vehicular en horas pico y promover transporte publico.\n");
        printf("- Incentivar rutas peatonales, bicicletas y movilidad compartida segun la cultura local.\n");
    }

    if ((zona->datosActualesIngresados && zona->so2Actual > LIMITE_SO2) ||
        (zona->prediccionesCalculadas && zona->prediccionSO2 > LIMITE_SO2)) {
        printf("- Revisar emisiones industriales y aplicar cierres temporales si el riesgo aumenta.\n");
        printf("- Coordinar controles con autoridades y sectores productivos para reducir impacto social.\n");
    }

    if ((zona->datosActualesIngresados && zona->pm25Actual > LIMITE_PM25) ||
        (zona->prediccionesCalculadas && zona->prediccionPM25 > LIMITE_PM25)) {
        printf("- Suspender actividades al aire libre para grupos sensibles.\n");
        printf("- Recomendar uso de mascarillas y controlar quemas de basura o vegetacion.\n");
    }

    printf("- Comunicar las alertas con lenguaje claro para barrios, escuelas y comercios.\n");
    printf("- Aumentar areas verdes y reforzar acciones ambientales de largo plazo.\n");
}

static void escribirRecomendacionesZona(FILE *archivo, Zona *zona)
{
    if ((zona->datosActualesIngresados && (zona->co2Actual > LIMITE_CO2 || zona->no2Actual > LIMITE_NO2)) ||
        (zona->prediccionesCalculadas && (zona->prediccionCO2 > LIMITE_CO2 || zona->prediccionNO2 > LIMITE_NO2))) {
        fprintf(archivo, "- Reducir el trafico vehicular en horas pico y promover transporte publico.\n");
        fprintf(archivo, "- Incentivar rutas peatonales, bicicletas y movilidad compartida segun la cultura local.\n");
    }

    if ((zona->datosActualesIngresados && zona->so2Actual > LIMITE_SO2) ||
        (zona->prediccionesCalculadas && zona->prediccionSO2 > LIMITE_SO2)) {
        fprintf(archivo, "- Revisar emisiones industriales y aplicar cierres temporales si el riesgo aumenta.\n");
        fprintf(archivo, "- Coordinar controles con autoridades y sectores productivos para reducir impacto social.\n");
    }

    if ((zona->datosActualesIngresados && zona->pm25Actual > LIMITE_PM25) ||
        (zona->prediccionesCalculadas && zona->prediccionPM25 > LIMITE_PM25)) {
        fprintf(archivo, "- Suspender actividades al aire libre para grupos sensibles.\n");
        fprintf(archivo, "- Recomendar uso de mascarillas y controlar quemas de basura o vegetacion.\n");
    }

    fprintf(archivo, "- Comunicar las alertas con lenguaje claro para barrios, escuelas y comercios.\n");
    fprintf(archivo, "- Aumentar areas verdes y reforzar acciones ambientales de largo plazo.\n");
}
