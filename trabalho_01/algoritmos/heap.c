// Heap Sort com max-heap, índices a partir de 0
#include "algoritmos.h"

// desce o elemento i até a posição certa; os filhos de i são 2i+1 e 2i+2
static void max_heapify(int A[], int i, int tam) {
    int e = 2 * i + 1, d = 2 * i + 2, maior = i, aux;
    // acha o maior entre o pai e os dois filhos
    if (e < tam && A[e] > A[maior])
        maior = e;
    if (d < tam && A[d] > A[maior])
        maior = d;
    // se um filho é maior, troca e continua descendo
    if (maior != i) {
        aux = A[i];
        A[i] = A[maior];
        A[maior] = aux;
        max_heapify(A, maior, tam);
    }
}

// transforma o vetor em max-heap, começando pelo último pai
static void build_max_heap(int A[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        max_heapify(A, i, n);
}

void heap(int A[], int n) {
    int aux;
    build_max_heap(A, n);
    for (int i = n - 1; i >= 1; i--) {
        // a raiz (o maior) vai para o fim e o heap diminui
        aux = A[0];
        A[0] = A[i];
        A[i] = aux;
        // restaura o max-heap sem o elemento que já está no lugar
        max_heapify(A, 0, i);
    }
}
