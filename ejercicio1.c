#include <stdio.h>

/*
 * Calcula la potencia entera de una base elevada a un exponente no negativo.
 */
int potencia(int base, int exp) {
    int resultado = 1;

    while (exp > 0) {
        resultado = resultado * base;
        exp = exp - 1;
    }

    return resultado;
}

/*
 * Retorna 1 si el numero es par y 0 si es impar.
 */
int es_par(int n) {
    return n % 2 == 0;
}

int main(void) {
    int base;
    int exp;
    int resultado;

    do {
        printf("Ingrese la base, distinta de cero: ");
        scanf("%d", &base);

        if (base == 0) {
            printf("Error: la base no puede ser cero.\n");
        }
    } while (base == 0);

    do {
        printf("Ingrese el exponente, no negativo: ");
        scanf("%d", &exp);

        if (exp < 0) {
            printf("Error: el exponente debe ser no negativo.\n");
        }
    } while (exp < 0);

    resultado = potencia(base, exp);

    printf("\nResultado: %d^%d = %d\n", base, exp, resultado);

    if (es_par(resultado)) {
        printf("El resultado es par.\n");
    } else {
        printf("El resultado es impar.\n");
    }

    return 0;
}
