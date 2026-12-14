#ifndef ALGORITMOS_H
#define ALGORITMOS_H

// Bubble Sort original
void bubble(int v[], int n);
// Bubble Sort que para quando uma passada não faz trocas
void bubble_melhorado(int v[], int n);
// Quick Sort com pivô no primeiro elemento
void quick_primeiro(int v[], int n);
// Quick Sort com pivô no elemento central
void quick_central(int v[], int n);
// Insertion Sort
void insertion(int v[], int n);
// Shell Sort com incrementos 2^k - 1
void shell(int v[], int n);
// Selection Sort
void selection(int v[], int n);
// Heap Sort com max-heap
void heap(int v[], int n);
// Merge Sort recursivo
void merge(int v[], int n);

#endif
