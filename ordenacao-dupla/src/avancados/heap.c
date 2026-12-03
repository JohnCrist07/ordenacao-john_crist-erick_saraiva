/* src/avancados/heap.c
 * Heap Sort com construção bottom-up de Floyd.
 */
#include <stddef.h>
#include "../algoritmos.h"

static inline void trocar(int *a, int *b, Metricas *m) {
    int temp = *a;
    *a = *b;
    *b = temp;
    m->trocas++;
}

static void sift_down(int *v, size_t n, size_t raiz, Metricas *m) {
    int valor = v[raiz];

    while (2 * raiz + 1 < n) {
        size_t filho = 2 * raiz + 1;

        if (filho + 1 < n) {
            m->comparacoes++;
            if (v[filho + 1] > v[filho]) {
                filho++;
            }
        }
        m->comparacoes++;
        if (v[filho] <= valor) {
            break;
        }

        v[raiz] = v[filho];
        m->trocas++;
        raiz = filho;
    }

    v[raiz] = valor;
}

void heapSort(int v[], int n, Metricas *m) {
    if (v == NULL || n < 2) {
        return;
    }

    size_t tam = (size_t)n;

    /* Construção do Max-Heap (Bottom-Up de Floyd) */
    for (size_t i = tam / 2; i > 0; i--) {
        sift_down(v, tam, i - 1, m);
    }

    /* Extração ordenada */
    for (size_t fim = tam - 1; fim > 0; fim--) {
        trocar(&v[0], &v[fim], m);
        sift_down(v, fim, 0, m);
    }
}
