// Mede o tempo dos 9 algoritmos e grava resultados/tempos.csv.
// Uso: ./medir          (rodada completa)
//      ./medir rapido   (tamanhos pequenos, só para conferir)
#define _POSIX_C_SOURCE 200809L  // necessário para clock_gettime com -std=c17
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#include "algoritmos/algoritmos.h"

#define REPETICOES 3

int tamanhos[] = {1000, 5000, 10000, 15000, 20000, 25000, 30000, 35000, 40000, 45000, 50000,
                  55000, 60000, 65000, 70000, 75000, 80000, 85000, 90000, 95000, 100000};
int tamanhos_rapido[] = {1000, 2000, 3000, 4000, 5000};
int *lista = tamanhos;
int qtd = sizeof(tamanhos) / sizeof(tamanhos[0]);

// tabela com os 9 algoritmos: nome e ponteiro para a função
struct Algoritmo {
    const char *nome;
    void (*ordena)(int[], int);
} algoritmos[] = {
    {"Bubble Sort", bubble},
    {"Bubble Sort melhorado", bubble_melhorado},
    {"Quick Sort (pivô primeiro)", quick_primeiro},
    {"Quick Sort (pivô central)", quick_central},
    {"Insertion Sort", insertion},
    {"Shell Sort", shell},
    {"Selection Sort", selection},
    {"Heap Sort", heap},
    {"Merge Sort", merge},
};
const char *entradas[] = {"crescente", "decrescente", "aleatoria"};

// devolve o tempo atual em segundos. Usa CLOCK_MONOTONIC em vez de clock() porque tem
// mais resolução, e alguns algoritmos ordenam 100000 elementos em menos de 1 ms.
double agora() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

// gera o vetor original de cada tipo de entrada
void gera_vetor(int v[], int n, const char *entrada) {
    if (strcmp(entrada, "aleatoria") == 0)
        srand(n);  // mesma semente para cada n: a entrada aleatória se repete
    for (int i = 0; i < n; i++) {
        if (strcmp(entrada, "crescente") == 0)
            v[i] = i;
        else if (strcmp(entrada, "decrescente") == 0)
            v[i] = n - i;
        else
            v[i] = rand();
    }
}

int esta_ordenado(int v[], int n) {
    for (int i = 0; i + 1 < n; i++)
        if (v[i] > v[i + 1])
            return 0;
    return 1;
}

// copia o original (fora do cronômetro), ordena, confere e devolve o tempo em segundos
double executa(struct Algoritmo *a, int original[], int trabalho[], int n, const char *entrada) {
    memcpy(trabalho, original, n * sizeof(int));
    double inicio = agora();
    a->ordena(trabalho, n);
    double tempo = agora() - inicio;
    if (!esta_ordenado(trabalho, n)) {
        printf("ERRO: %s não ordenou a entrada %s com n = %d\n", a->nome, entrada, n);
        exit(1);
    }
    return tempo;
}

void imprime_decorrido(double inicio) {
    int s = (int)(agora() - inicio);
    printf("(decorrido: %02d:%02d:%02d)\n", s / 3600, s % 3600 / 60, s % 60);
}

// roda toda a medição
void *medicao(void *arg) {
    (void)arg;
    int nalg = sizeof(algoritmos) / sizeof(algoritmos[0]);
    int nent = sizeof(entradas) / sizeof(entradas[0]);
    int maximo = lista[qtd - 1];
    int *original = malloc(maximo * sizeof(int));
    int *trabalho = malloc(maximo * sizeof(int));

    mkdir("resultados", 0777);
    FILE *csv = fopen("resultados/tempos.csv", "w");
    if (csv == NULL) {
        printf("Não foi possível criar resultados/tempos.csv\n");
        exit(1);
    }
    fprintf(csv, "algoritmo,entrada,n,t1,t2,t3,media\n");

    double inicio_total = agora();
    int bloco = 0;
    for (int a = 0; a < nalg; a++) {
        for (int e = 0; e < nent; e++) {
            bloco++;
            double inicio_bloco = agora();
            for (int k = 0; k < qtd; k++) {
                int n = lista[k];
                gera_vetor(original, n, entradas[e]);
                // uma execução de aquecimento, descartada
                executa(&algoritmos[a], original, trabalho, n, entradas[e]);
                // três execuções medidas
                double t[REPETICOES], soma = 0;
                for (int r = 0; r < REPETICOES; r++) {
                    t[r] = executa(&algoritmos[a], original, trabalho, n, entradas[e]);
                    soma += t[r];
                }
                double media = soma / REPETICOES;
                fprintf(csv, "%s,%s,%d,%.9f,%.9f,%.9f,%.9f\n", algoritmos[a].nome, entradas[e],
                        n, t[0], t[1], t[2], media);
                printf("    n = %6d  media = %.6f s\n", n, media);
                fflush(stdout);
            }
            int decimos = (int)((agora() - inicio_bloco) * 10 + 0.5);
            printf("[%02d/%02d] %s - %s: %d,%d s ", bloco, nalg * nent, algoritmos[a].nome,
                   entradas[e], decimos / 10, decimos % 10);
            imprime_decorrido(inicio_total);
            fflush(stdout);
            fflush(csv);
        }
    }
    fclose(csv);
    free(original);
    free(trabalho);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "rapido") == 0) {
        lista = tamanhos_rapido;
        qtd = sizeof(tamanhos_rapido) / sizeof(tamanhos_rapido[0]);
    }
    // O Quick Sort é recursivo e, no pior caso, a recursão chega a cerca de 100000 níveis.
    // A pilha padrão (8 MB) não aguenta, então a medição roda numa thread com pilha de 512 MB.
    pthread_attr_t attr;
    pthread_t thread;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 512UL * 1024 * 1024);
    pthread_create(&thread, &attr, medicao, NULL);
    pthread_join(thread, NULL);
    return 0;
}
