/* src/avancados/quick.c
 * Quick Sort com pivô por mediana de três, particionamento de Hoare
 * e eliminação de recursão de cauda (recursão sempre na menor partição,
 * garantindo profundidade de pilha O(log n)).
 * Escolha do pivô: mediana entre v[esq], v[meio] e v[dir] para evitar
 * degeneração O(n²) em entradas já ordenadas ou invertidas.
 */
#include <stddef.h>
#include "../algoritmos.h"

static inline void trocar(int *a, int *b, Metricas *m) {
    int temp = *a;
    *a = *b;
    *b = temp;
    m->trocas++;
}

static void quick_sort_rec(int *v, size_t esq, size_t dir, Metricas *m) {
    while (esq < dir) {
        size_t meio = esq + (dir - esq) / 2;

        /* Escolha do pivô: mediana de três entre v[esq], v[meio] e v[dir] */
        m->comparacoes++;
        if (v[meio] < v[esq]) trocar(&v[esq], &v[meio], m);

        m->comparacoes++;
        if (v[dir] < v[esq]) trocar(&v[esq], &v[dir], m);

        m->comparacoes++;
        if (v[dir] < v[meio]) trocar(&v[meio], &v[dir], m);

        int pivo = v[meio];

        /* Particionamento de Hoare */
        size_t i = esq;
        size_t j = dir;

        while (1) {
            while (1) {
                m->comparacoes++;
                if (v[i] < pivo) {
                    i++;
                } else {
                    break;
                }
            }
            while (1) {
                m->comparacoes++;
                if (v[j] > pivo) {
                    j--;
                } else {
                    break;
                }
            }

            if (i >= j) {
                break;
            }

            trocar(&v[i], &v[j], m);
            i++;
            j--;
        }

        size_t p = j;

        /* Eliminação de recursão de cauda: recursão sempre na menor metade */
        if (p - esq < dir - (p + 1)) {
            if (esq < p) quick_sort_rec(v, esq, p, m);
            esq = p + 1;
        } else {
            if (p + 1 < dir) quick_sort_rec(v, p + 1, dir, m);
            dir = p;
        }
    }
}

void quickSort(int v[], int n, Metricas *m) {
    if (v == NULL || n < 2) {
        return;
    }
    quick_sort_rec(v, 0, (size_t)n - 1, m);
}
