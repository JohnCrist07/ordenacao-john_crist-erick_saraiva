/* src/avancados/merge.c
 * Merge Sort com alocação única de vetor auxiliar e atalho de pré-ordenação.
 */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "../algoritmos.h"

static void intercalar(int *v, int *aux, size_t esq, size_t meio, size_t dir, Metricas *m) {
    for (size_t k = esq; k <= dir; k++) {
        aux[k] = v[k];
        m->trocas++;
    }

    size_t i = esq;
    size_t j = meio + 1;

    for (size_t k = esq; k <= dir; k++) {
        if (i > meio) {
            v[k] = aux[j++];
            m->trocas++;
        } else if (j > dir) {
            v[k] = aux[i++];
            m->trocas++;
        } else {
            m->comparacoes++;
            if (aux[i] <= aux[j]) { /* <= preserva estabilidade */
                v[k] = aux[i++];
            } else {
                v[k] = aux[j++];
            }
            m->trocas++;
        }
    }
}

static void merge_sort_rec(int *v, int *aux, size_t esq, size_t dir, Metricas *m) {
    if (esq >= dir) {
        return;
    }

    size_t meio = esq + (dir - esq) / 2;

    merge_sort_rec(v, aux, esq, meio, m);
    merge_sort_rec(v, aux, meio + 1, dir, m);

    /* Atalho de pré-ordenação: evita intercalar se metades já estiverem em ordem */
    m->comparacoes++;
    if (v[meio] <= v[meio + 1]) {
        return;
    }

    intercalar(v, aux, esq, meio, dir, m);
}

void mergeSort(int v[], int n, Metricas *m) {
    if (v == NULL || n < 2) {
        return;
    }

    size_t tam = (size_t)n;
    int *aux = malloc(tam * sizeof(int));
    if (aux == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memória no mergeSort\n");
        return;
    }

    merge_sort_rec(v, aux, 0, tam - 1, m);

    free(aux);
}
