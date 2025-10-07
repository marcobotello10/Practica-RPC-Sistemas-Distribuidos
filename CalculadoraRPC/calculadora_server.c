#include "calculadora.h"

int *
suma_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int  result;
    result = argp->num1 + argp->num2;
    return &result;
}

int *
resta_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int  result;
    result = argp->num1 - argp->num2;
    return &result;
}

int *
multiplica_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int  result;
    result = argp->num1 * argp->num2;
    return &result;
}

int *
divide_1_svc(operandos *argp, struct svc_req *rqstp)
{
    static int  result;
    if (argp->num2 == 0) {
        result = 0; // Manejo simple de división por cero
    } else {
        result = argp->num1 / argp->num2;
    }
    return &result;
}
