#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4

/*
 * Cuenta la cantidad de unos presentes en una fila especifica.
 */
int contar_unos_fila(int m[][SIZE], int fila);

/*
 * Cuenta la cantidad de unos presentes en una columna especifica.
 */
int contar_unos_columna(int m[][SIZE], int col);

/*
 * Verifica si la matriz corresponde a una matriz identidad.
 */
int es_identidad(int m[][SIZE]);

/*
 * Verifica si existe al menos una fila compuesta totalmente por unos.
 */
int tiene_fila_completa(int m[][SIZE]);

/*
 * Verifica si existe al menos una columna compuesta totalmente por unos.
 */
int tiene_columna_completa(int m[][SIZE]);

/*
 * Imprime una matriz cuadrada de tamano SIZE.
 */
void imprimir_matriz(int m[][SIZE]);

/*
 * Imprime el analisis solicitado para una matriz.
 */
void analizar_matriz(int m[][SIZE]);

/*
 * Genera una matriz binaria aleatoria.
 */
void generar_matriz_aleatoria(int m[][SIZE]);

/*
 * Genera una matriz identidad de tamano SIZE.
 */
void generar_matriz_identidad(int m[][SIZE]);

int contar_unos_fila(int m[][SIZE], int fila) {
    int contador = 0;
    int j;

    for (j = 0; j < SIZE; j++) {
        if (m[fila][j] == 1) {
            contador++;
        }
    }

    return contador;
}

int contar_unos_columna(int m[][SIZE], int col) {
    int contador = 0;
    int i;

    for (i = 0; i < SIZE; i++) {
        if (m[i][col] == 1) {
            contador++;
        }
    }

    return contador;
}

int es_identidad(int m[][SIZE]) {
    int i;
    int j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (i == j && m[i][j] != 1) {
                return 0;
            }

            if (i != j && m[i][j] != 0) {
                return 0;
            }
        }
    }

    return 1;
}

int tiene_fila_completa(int m[][SIZE]) {
    int i;

    for (i = 0; i < SIZE; i++) {
        if (contar_unos_fila(m, i) == SIZE) {
            return 1;
        }
    }

    return 0;
}

int tiene_columna_completa(int m[][SIZE]) {
    int j;

    for (j = 0; j < SIZE; j++) {
        if (contar_unos_columna(m, j) == SIZE) {
            return 1;
        }
    }

    return 0;
}

void imprimir_matriz(int m[][SIZE]) {
    int i;
    int j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

void analizar_matriz(int m[][SIZE]) {
    imprimir_matriz(m);

    printf("Es matriz identidad: %s\n", es_identidad(m) ? "si" : "no");
    printf("Tiene fila completa de unos: %s\n",
           tiene_fila_completa(m) ? "si" : "no");
    printf("Tiene columna completa de unos: %s\n",
           tiene_columna_completa(m) ? "si" : "no");
}

void generar_matriz_aleatoria(int m[][SIZE]) {
    int i;
    int j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            m[i][j] = rand() % 2;
        }
    }
}

void generar_matriz_identidad(int m[][SIZE]) {
    int i;
    int j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (i == j) {
                m[i][j] = 1;
            } else {
                m[i][j] = 0;
            }
        }
    }
}

int main(void) {
    int matriz_ingresada[SIZE][SIZE];
    int matriz_aleatoria[SIZE][SIZE];

    srand(time(NULL));

    generar_matriz_identidad(matriz_ingresada);

    printf("Matriz ingresada:\n");
    analizar_matriz(matriz_ingresada);

    generar_matriz_aleatoria(matriz_aleatoria);

    printf("\nMatriz aleatoria:\n");
    analizar_matriz(matriz_aleatoria);

    return 0;
}
