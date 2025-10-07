
#include "calculadora.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void
calc_prog_1(char *host, char *operacion, int num1, int num2)
{
    CLIENT *clnt;
    int  *result;
    operandos operandos_arg; // Creamos la estructura

#ifndef	DEBUG
    clnt = clnt_create (host, CALC_PROG, CALC_VERS, "udp");
    if (clnt == NULL) {
        clnt_pcreateerror (host);
        exit (1);
    }
#endif	/* DEBUG */

    // Llenamos la estructura con nuestros números
    operandos_arg.num1 = num1;
    operandos_arg.num2 = num2;

    if (strcmp(operacion, "suma") == 0) {
        result = suma_1(&operandos_arg, clnt);
    } else if (strcmp(operacion, "resta") == 0) {
        result = resta_1(&operandos_arg, clnt);
    } else if (strcmp(operacion, "multiplica") == 0) {
        result = multiplica_1(&operandos_arg, clnt);
    } else if (strcmp(operacion, "divide") == 0) {
        result = divide_1(&operandos_arg, clnt);
    } else {
        fprintf(stderr, "Operación no válida: %s\n", operacion);
        exit(1);
    }

    if (result == (int *) NULL) {
        clnt_perror (clnt, "call failed");
    } else {
        printf("El resultado de la %s es: %d\n", operacion, *result);
    }
#ifndef	DEBUG
    clnt_destroy (clnt);
#endif	 /* DEBUG */
}

int
main (int argc, char *argv[])
{
    if (argc < 5) {
        printf ("Uso: %s <host> <operacion> <numero1> <numero2>\n", argv[0]);
        printf ("Operaciones: suma, resta, multiplica, divide\n");
        exit (1);
    }

    char *host = argv[1];
    char *operacion = argv[2];
    int num1 = atoi(argv[3]);
    int num2 = atoi(argv[4]);

    calc_prog_1(host, operacion, num1, num2);
    exit (0);
}

