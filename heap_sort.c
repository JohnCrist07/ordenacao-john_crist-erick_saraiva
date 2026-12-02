#include <stddef.h>

typedef struct {
    unsigned long long comparacoes;
    unsigned long long movimentacoes;
    double tempo_ms;
} Metricas;

static inline void trocar(int *a, int *b, Metricas *m) {
    int temp = *a;
    *a = *b;
    *b = temp;
    if (m) m->movimentacoes += 3;
}

static void sift_down(int *v, size_t n, size_t raiz, Metricas *m) {
    int valor = v[raiz];
    if (m) m->movimentacoes++;

    while (2 * raiz + 1 < n) {
        size_t filho = 2 * raiz + 1;

        if (filho + 1 < n) {
            if (m) m->comparacoes++;
            if (v[filho + 1] > v[filho]) {
                filho++;
            }
        }

        if (m) m->comparacoes++;
        if (v[filho] <= valor) {
            break;
        }

        v[raiz] = v[filho];
        if (m) m->movimentacoes++;
        raiz = filho;
    }

    v[raiz] = valor;
    if (m) m->movimentacoes++;
}

void heap_sort(int *vetor, size_t n, Metricas *m) {
    if (!vetor || n < 2) return;

    /* Construção do Max-Heap (Bottom-Up de Floyd) */
    for (size_t i = n / 2; i > 0; i--) {
        sift_down(vetor, n, i - 1, m);
    }

    /* Extração ordenada */
    for (size_t fim = n - 1; fim > 0; fim--) {
        trocar(&vetor[0], &vetor[fim], m);
        sift_down(vetor, fim, 0, m);
    }
}