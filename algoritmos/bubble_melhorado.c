// Bubble Sort melhorado, com variável de troca
#include "algoritmos.h"

void bubble_melhorado(int x[], int n) {
    int i, j, aux;
    int troca = 1;
    // para assim que uma passada inteira não trocar nada
    for (j = 0; j < n - 1 && troca; j++) {
        troca = 0;
        // percorre o vetor comparando vizinhos
        for (i = 0; i < n - j - 1; i++) {
            // se estão fora de ordem, troca e avisa que houve troca
            if (x[i] > x[i + 1]) {
                troca = 1;
                aux = x[i];
                x[i] = x[i + 1];
                x[i + 1] = aux;
            }
        }
    }
}
