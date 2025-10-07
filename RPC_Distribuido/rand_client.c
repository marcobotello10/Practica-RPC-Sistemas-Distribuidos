#include "rand.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Esta función contiene la lógica para llamar a los procedimientos remotos.
 * La lógica viene del archivo original random_local.c [cite: 55-65]
 */
void
rand_prog_1(char *host, long semilla, int iteraciones)
{
    CLIENT *clnt;
    void  *result_1;
    double  inicializa_random_1_arg;
    double  *result_2;
    char *obtiene_siguiente_random_1_arg;
    int i;

#ifndef	DEBUG
    clnt = clnt_create (host, RAND_PROG, RAND_VERS, "udp");
    if (clnt == NULL) {
        clnt_pcreateerror (host);
        exit (1);
    }
#endif	/* DEBUG */

    // 1. Llamar a la función remota para inicializar la semilla
    inicializa_random_1_arg = semilla;
    result_1 = inicializa_random_1(&inicializa_random_1_arg, clnt);
    if (result_1 == (void *) NULL) {
        clnt_perror (clnt, "call failed");
    }

    // 2. Bucle para obtener los números aleatorios del servidor
    for (i = 0; i < iteraciones; i++) {
        result_2 = obtiene_siguiente_random_1((void*)&obtiene_siguiente_random_1_arg, clnt);
        if (result_2 == (double *) NULL) {
            clnt_perror (clnt, "call failed");
        } else {
            printf("%d: %f\n", i, *result_2);
        }
    }
#ifndef	DEBUG
    clnt_destroy (clnt);
#endif	 /* DEBUG */
}


int
main (int argc, char *argv[])
{
    char *host;
    long semilla;
    int iteraciones;

    if (argc < 4) {
        printf ("Uso: %s <host_servidor> <semilla> <iteraciones>\n", argv[0]);
        exit (1);
    }

    host = argv[1];
    semilla = atol(argv[2]);
    iteraciones = atoi(argv[3]);

    rand_prog_1(host, semilla, iteraciones);
    exit (0);
}
