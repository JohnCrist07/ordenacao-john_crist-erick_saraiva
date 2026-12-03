/* src/bench.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

typedef void (*SortFn)(int[], int, Metricas *);

typedef struct {
    const char *nome;
    SortFn fn;
    int avancado; /* 1 se também roda com n = 500000 */
} Algoritmo;

static void geraEntrada(int v[], int n, const char *tipo) {
    if (strcmp(tipo, "aleatorio") == 0) {
        srand(42);
        for (int i = 0; i < n; i++) {
            v[i] = rand() % 1000000;
        }
    } else if (strcmp(tipo, "crescente") == 0) {
        for (int i = 0; i < n; i++) {
            v[i] = i;
        }
    } else {
        for (int i = 0; i < n; i++) {
            v[i] = n - i;
        }
    }
}

int main(void) {
    const Algoritmo algs[] = {
        {"bubble", bubbleSort, 0},
        {"selection", selectionSort, 0},
        {"insertion", insertionSort, 0},
        {"merge", mergeSort, 1},
        {"quick", quickSort, 1},
        {"heap", heapSort, 1},
    };
    const size_t num_algs = sizeof(algs) / sizeof(algs[0]);
    const char *tipos[] = {"aleatorio", "crescente", "decrescente"};
    const size_t num_tipos = sizeof(tipos) / sizeof(tipos[0]);
    const int tamanhos[] = {1000, 5000, 10000, 50000, 500000};
    const size_t num_tamanhos = sizeof(tamanhos) / sizeof(tamanhos[0]);
    const int REPS = 5;

    printf("algoritmo,tipo,n,tempo_ms,comparacoes,trocas\n");

    for (size_t a = 0; a < num_algs; a++) {
        for (size_t t = 0; t < num_tipos; t++) {
            for (size_t s = 0; s < num_tamanhos; s++) {
                int n = tamanhos[s];
                if (n == 500000 && !algs[a].avancado) {
                    continue;
                }

                int *orig = malloc((size_t)n * sizeof(int));
                int *v = malloc((size_t)n * sizeof(int));
                if (orig == NULL || v == NULL) {
                    fprintf(stderr, "falta de memória para n=%d\n", n);
                    free(orig);
                    free(v);
                    return 1;
                }

                geraEntrada(orig, n, tipos[t]);

                double soma_ms = 0.0;
                Metricas ultima = {0, 0};

                for (int r = 0; r < REPS; r++) {
                    memcpy(v, orig, (size_t)n * sizeof(int));
                    Metricas m = {0, 0};

                    clock_t ini = clock();
                    algs[a].fn(v, n, &m);
                    clock_t fim = clock();

                    soma_ms += 1000.0 * (double)(fim - ini) / CLOCKS_PER_SEC;
                    ultima = m;
                }

                double media_ms = soma_ms / REPS;
                printf("%s,%s,%d,%.3f,%lu,%lu\n",
                       algs[a].nome, tipos[t], n, media_ms,
                       ultima.comparacoes, ultima.trocas);

                free(orig);
                free(v);
            }
        }
    }

    return 0;
}
