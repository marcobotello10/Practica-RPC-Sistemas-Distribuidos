#include "rand.h"
#include <stdlib.h> // Necesario para srandom() y random()

/*
 * Implementación de la función remota para inicializar la semilla.
 * La lógica viene del archivo original random_funcion.c [cite: 74-76]
 */
void *
inicializa_random_1_svc(double *argp, struct svc_req *rqstp)
{
    static char * result;
    srandom((long)*argp);
    return (void *) &result;
}

/*
 * Implementación de la función remota para obtener el siguiente número.
 * La lógica viene del archivo original random_funcion.c [cite: 77-79]
 */
double *
obtiene_siguiente_random_1_svc(void *argp, struct svc_req *rqstp)
{
    static double result;
    result = random();
    return &result;
}
