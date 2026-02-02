#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

int main() {
    int n;

    // Solicitud tamaño del arreglo
    printf("Ingrese el tamaño de los arreglos: ");
    scanf("%d", &n);

    // Crear arreglos dinámicos
    int *A = (int*)malloc(n * sizeof(int));
    int *B = (int*)malloc(n * sizeof(int));
    int *C = (int*)malloc(n * sizeof(int));

    // Inicializar  para números aleatorios
    srand(time(NULL));

    // Llenar arreglos A y B con números aleatorios entre 0 y 99
    for(int i = 0; i < n; i++) {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
    }

    // Suma paralela usando OpenMP
    #pragma omp parallel for
    for(int i = 0; i < n; i++) {
        C[i] = A[i] + B[i];
    }

    // Imprimir los primeros 10 elementos para verificar
    printf("\nPrimeros 10 elementos de la suma:\n");
    for(int i = 0; i < 10 && i < n; i++) {
        printf("C[%d] = %d + %d = %d\n", i, A[i], B[i], C[i]);
    }

    // Liberar memoria
    free(A);
    free(B);
    free(C);

    return 0;
}
