// Selection Sort
#include "algoritmos.h"

void selection(int x[], int n) {
    int i, j, menor, index;
    for (i = 0; i < n - 1; i++) {
        // procura o menor elemento de x[i..n-1]
        menor = x[i];
        index = i;
        for (j = i + 1; j < n; j++) {
            if (x[j] < menor) {
                menor = x[j];
                index = j;
            }
        }
        // coloca o menor na posição i (a troca é feita sempre, como no slide)
        x[index] = x[i];
        x[i] = menor;
    }
}
