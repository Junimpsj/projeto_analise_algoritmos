// Quick Sort recursivo, pivô no elemento central
#include "algoritmos.h"

// separa o vetor em torno do pivô e devolve a posição final dele
static int particao(int x[], int lb, int ub) {
    // o elemento central troca com o primeiro e vira o pivô
    int meio = (lb + ub) / 2;
    int aux = x[meio];
    x[meio] = x[lb];
    x[lb] = aux;

    int pivo = x[lb];
    int down = lb, up = ub;
    while (down < up) {
        // procura um elemento maior que o pivô
        while (x[down] <= pivo && down < ub)
            down++;
        // procura um elemento menor ou igual ao pivô
        while (x[up] > pivo)
            up--;
        // se os dois se encontram fora de lugar, troca
        if (down < up) {
            aux = x[down];
            x[down] = x[up];
            x[up] = aux;
        }
    }
    // o pivô troca com up e fica na posição final
    x[lb] = x[up];
    x[up] = pivo;
    return up;
}

static void quick(int x[], int lb, int ub) {
    if (lb >= ub)
        return;
    int j = particao(x, lb, ub);
    // ordena a parte da esquerda e a da direita do pivô
    quick(x, lb, j - 1);
    quick(x, j + 1, ub);
}

void quick_central(int v[], int n) {
    quick(v, 0, n - 1);
}
