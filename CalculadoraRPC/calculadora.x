struct operandos {
    int num1;
    int num2;
};

program CALC_PROG {
    version CALC_VERS {
        int SUMA(operandos) = 1;
        int RESTA(operandos) = 2;
        int MULTIPLICA(operandos) = 3;
        int DIVIDE(operandos) = 4;
    } = 1;
} = 0x20000001;
