// Insertion Sort
#include "algoritmos.h"

void insertion(int x[], int n) {
    int i, k, y;
    for (k = 1; k < n; k++) {
        // y é o próximo elemento a inserir na parte já ordenada
        y = x[k];
        // desloca para a direita os elementos maiores que y
        for (i = k - 1; i >= 0 && x[i] > y; i--)
            x[i + 1] = x[i];
        // coloca y no buraco que sobrou
        x[i + 1] = y;
    }
}
