// Merge Sort recursivo
// merge_sort é o MergeSort dos slides e merge_intercala é o Merge dos slides.
#include <stdlib.h>

#include "algoritmos.h"

// intercala A[e..q] e A[q+1..d], que já estão ordenados
static void merge_intercala(int A[], int e, int q, int d) {
    int n1 = q - e + 1, n2 = d - q;
    int i, j, k;
    // copia as duas metades para vetores auxiliares
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));
    if (L == NULL || R == NULL)
        abort();
    for (i = 0; i < n1; i++)
        L[i] = A[e + i];
    for (j = 0; j < n2; j++)
        R[j] = A[q + 1 + j];
    // devolve para A sempre o menor entre os dois primeiros
    i = 0; j = 0; k = e;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            A[k++] = L[i++];
        else
            A[k++] = R[j++];
    }
    // copia o que sobrou de uma das metades
    while (i < n1)
        A[k++] = L[i++];
    while (j < n2)
        A[k++] = R[j++];
    free(L);
    free(R);
}

static void merge_sort(int A[], int e, int d) {
    if (e < d) {
        int q = (e + d) / 2;
        // ordena cada metade e depois intercala
        merge_sort(A, e, q);
        merge_sort(A, q + 1, d);
        merge_intercala(A, e, q, d);
    }
}

void merge(int v[], int n) {
    merge_sort(v, 0, n - 1);
}
