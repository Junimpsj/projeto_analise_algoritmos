// Bubble Sort original
#include "algoritmos.h"

void bubble(int x[], int n) {
    int i, j, aux;
    // cada passada leva o maior elemento restante para o fim
    for (j = 0; j < n - 1; j++) {
        // percorre o vetor comparando vizinhos
        for (i = 0; i < n - j - 1; i++) {
            // se estão fora de ordem, troca
            if (x[i] > x[i + 1]) {
                aux = x[i];
                x[i] = x[i + 1];
                x[i + 1] = aux;
            }
        }
    }
}
