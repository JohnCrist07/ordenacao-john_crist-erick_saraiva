/* src/basicos/selection.c
 * Selection Sort bidirecional (Double Selection Sort).
 * Em cada passada identifica simultaneamente o menor e o maior elemento
 * do subvetor v[esq..dir] e os posiciona nas extremidades.
 */
#include <stddef.h>
#include "../algoritmos.h"

static void trocar(int *a, int *b, Metricas *m) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
    m->trocas++;
}

void selectionSort(int v[], int n, Metricas *m) {
    if (v == NULL || n < 2) {
        return;
    }

    size_t esq = 0;
    size_t dir = (size_t)n - 1;

    while (esq < dir) {
        size_t min_idx = esq;
        size_t max_idx = esq;

        for (size_t i = esq + 1; i <= dir; i++) {
            m->comparacoes++;
            if (v[i] < v[min_idx]) {
                min_idx = i;
            } else {
                /* só compara com o máximo se não for novo mínimo */
                m->comparacoes++;
                if (v[i] > v[max_idx]) {
                    max_idx = i;
                }
            }
        }

        if (min_idx != esq) {
            trocar(&v[esq], &v[min_idx], m);

            /* se o maior estava em esq, foi movido para min_idx pela troca */
            if (max_idx == esq) {
                max_idx = min_idx;
            }
        }

        if (max_idx != dir) {
            trocar(&v[dir], &v[max_idx], m);
        }

        esq++;
        dir--;
    }
}
