#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

void generar_arreglo(int *arr, int n) {
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
}

void sumar_arreglos_paralelo(int *A, int *B, int *C, int N, int chunk) {
    int num_threads = (N + chunk - 1) / chunk; 
    if(num_threads < 1) num_threads = 1;

    #pragma omp parallel num_threads(num_threads)
    {
        int tid = omp_get_thread_num();

        #pragma omp for schedule(static, chunk)
        for(int i = 0; i < N; i++) {
            C[i] = A[i] + B[i];
            
            // Imprimir solo el primer índice de cada hilo
            if(i % chunk == 0)
                printf("Hilo %d procesando índice %d: %d + %d = %d\n",
                   tid, i, A[i], B[i], C[i]);
            
        }

        #pragma omp single
        printf("Número de hilos realmente usados: %d\n", omp_get_num_threads());
    }
}

void imprimir_resultados(int *A, int *B, int *C, int mostrar, int N) {
    int max = (mostrar < N) ? mostrar : N;
    printf("\nPrimeros %d elementos de la suma:\n", max);
    for(int i = 0; i < max; i++) {
        printf("C[%d] = %d + %d = %d\n", i, A[i], B[i], C[i]);
    }
}

int main() {
    int N, chunk, mostrar;

    printf("Ingrese el tamaño total de los arreglos (N): ");
    scanf("%d", &N);
    printf("Ingrese el tamaño del chunk (cantidad de elementos por hilo): ");
    scanf("%d", &chunk);
    printf("Ingrese la cantidad de elementos a mostrar: ");
    scanf("%d", &mostrar);

    int *A = (int*)malloc(N * sizeof(int));
    int *B = (int*)malloc(N * sizeof(int));
    int *C = (int*)malloc(N * sizeof(int));

    srand(time(NULL));

    generar_arreglo(A, N);
    generar_arreglo(B, N);

    sumar_arreglos_paralelo(A, B, C, N, chunk);

    imprimir_resultados(A, B, C, mostrar, N);

    free(A);
    free(B);
    free(C);

    return 0;
}
