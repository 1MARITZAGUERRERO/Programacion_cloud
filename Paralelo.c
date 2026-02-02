#include <stdio.h>
#include <omp.h>

int main() {
    int A[10] = {1,2,3,4,5,6,7,8,9,10};
    int B[10] = {11,12,13,14,15,16,17,18,19,20};
    int C[10]; 

    // Paralelizar la suma con 2 hilos
    #pragma omp parallel num_threads(2)
    {
        int tid = omp_get_thread_num(); // ID del hilo
        int start, end;

        if(tid == 0) { // hilo 0
            start = 0;
            end = 4;
        } else {       // hilo 1
            start = 5;
            end = 9;
        }

        for(int i = start; i <= end; i++) {
            C[i] = A[i] + B[i];
            printf("Hilo %d sumó índice %d: %d + %d = %d\n", tid, i, A[i], B[i], C[i]);
        }
    }

    printf("\nResultado final del arreglo C:\n");
    for(int i = 0; i < 10; i++) {
        printf("C[%d] = %d\n", i, C[i]);
    }

    return 0;
}
