#include <stdio.h>

int main() {
    int A[10] = {1,2,3,4,5,6,7,8,9,10};
    int B[10] = {11,12,13,14,15,16,17,18,19,20};
    int C[10]; // arreglo para guardar la suma

    // Sumar elemento por elemento
    for(int i = 0; i < 10; i++) {
        C[i] = A[i] + B[i];
    }

    // Imprimir resultados
    printf("Suma de A y B:\n");
    for(int i = 0; i < 10; i++) {
        printf("C[%d] = %d + %d = %d\n", i, A[i], B[i], C[i]);
    }

    return 0;
}