#include <stdio.h>

#define MAX_SENSORES 10

typedef enum { NORMAL, ALERTA, FALLO } EstadoSensor;

typedef struct {
    int id;
    float valor;
    EstadoSensor estado;
} Lectura;

EstadoSensor clasificar(float valor);
int contar_estado(Lectura s[], int n, EstadoSensor e);
int lectura_extrema(Lectura s[], int n);
const char *estado_a_texto(EstadoSensor estado);
float distancia_a_centro(float valor);

EstadoSensor clasificar(float valor) {
    if (valor >= 40.0f && valor <= 60.0f) {
        return NORMAL;
    }

    if ((valor >= 20.0f && valor < 40.0f) ||
        (valor > 60.0f && valor <= 80.0f)) {
        return ALERTA;
    }

    return FALLO;
}

int contar_estado(Lectura s[], int n, EstadoSensor e) {
    int contador = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (s[i].estado == e) {
            contador++;
        }
    }

    return contador;
}

float distancia_a_centro(float valor) {
    float diferencia = valor - 50.0f;

    if (diferencia < 0.0f) {
        diferencia = -diferencia;
    }

    return diferencia;
}

int lectura_extrema(Lectura s[], int n) {
    int indice_extremo = 0;
    float distancia_maxima = distancia_a_centro(s[0].valor);
    int i;

    for (i = 1; i < n; i++) {
        float distancia_actual = distancia_a_centro(s[i].valor);

        if (distancia_actual > distancia_maxima) {
            distancia_maxima = distancia_actual;
            indice_extremo = i;
        }
    }

    return indice_extremo;
}

const char *estado_a_texto(EstadoSensor estado) {
    switch (estado) {
        case NORMAL:
            return "NORMAL";
        case ALERTA:
            return "ALERTA";
        case FALLO:
            return "FALLO";
        default:
            return "DESCONOCIDO";
    }
}

int main(void) {
    Lectura sensores[MAX_SENSORES];
    int i;
    int indice_extremo;

    printf("Ingreso de lecturas de sensores\n\n");

    for (i = 0; i < MAX_SENSORES; i++) {
        printf("Sensor %d\n", i + 1);

        printf("Ingrese el identificador: ");
        scanf("%d", &sensores[i].id);

        printf("Ingrese el valor medido: ");
        scanf("%f", &sensores[i].valor);

        sensores[i].estado = clasificar(sensores[i].valor);

        printf("\n");
    }

    printf("Tabla de lecturas\n");
    printf("-------------------------------\n");
    printf("%-10s %-10s %-10s\n", "ID", "Valor", "Estado");
    printf("-------------------------------\n");

    for (i = 0; i < MAX_SENSORES; i++) {
        printf("%-10d %-10.2f %-10s\n",
               sensores[i].id,
               sensores[i].valor,
               estado_a_texto(sensores[i].estado));
    }

    printf("-------------------------------\n");

    printf("\nConteo por estado:\n");
    printf("NORMAL: %d\n", contar_estado(sensores, MAX_SENSORES, NORMAL));
    printf("ALERTA: %d\n", contar_estado(sensores, MAX_SENSORES, ALERTA));
    printf("FALLO: %d\n", contar_estado(sensores, MAX_SENSORES, FALLO));

    indice_extremo = lectura_extrema(sensores, MAX_SENSORES);

    printf("\nLectura mas alejada del centro del rango normal:\n");
    printf("ID: %d\n", sensores[indice_extremo].id);
    printf("Valor: %.2f\n", sensores[indice_extremo].valor);

    return 0;
}
