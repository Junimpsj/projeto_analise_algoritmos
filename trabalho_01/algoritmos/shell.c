// Shell Sort com incrementos 2^k - 1
#include "algoritmos.h"

void shell(int x[], int n) {
    int i, j, y;
    // começa pelo maior incremento 2^k - 1 menor que n
    int h = 1;
    while (2 * h + 1 < n)
        h = 2 * h + 1;
    // reduz o incremento até 1 (h = 7, 3, 1 ...)
    for (; h >= 1; h = (h - 1) / 2) {
        // insertion sort entre elementos distantes h posições
        for (i = h; i < n; i++) {
            y = x[i];
            for (j = i - h; j >= 0 && x[j] > y; j -= h)
                x[j + h] = x[j];
            x[j + h] = y;
        }
    }
}
