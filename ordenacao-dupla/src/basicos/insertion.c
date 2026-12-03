/* src/basicos/insertion.c
 * Insertion Sort com busca binária (Binary Insertion Sort) e atalho de melhor caso.
 * Usa busca binária no prefixo ordenado para reduzir comparações a O(n log n),
 * mantendo estabilidade (<=) e melhor caso O(n) em vetores já ordenados.
 * Cada deslocamento de elemento conta como 1 movimentação em m->trocas.
 */
#include <stddef.h>
#include "../algoritmos.h"

void insertionSort(int v[], int n, Metricas *m) {
    if (v == NULL || n < 2) {
        return;
    }

    size_t tam = (size_t)n;

    for (size_t i = 1; i < tam; i++) {
        int chave = v[i];

        /* Atalho do melhor caso: já está na posição correta */
        m->comparacoes++;
        if (v[i - 1] <= chave) {
            continue;
        }

        size_t esq = 0;
        size_t dir = i;

        while (esq < dir) {
            size_t meio = esq + (dir - esq) / 2;

            m->comparacoes++;
            if (v[meio] <= chave) {
                esq = meio + 1; /* iguais ficam à esquerda: estabilidade */
            } else {
                dir = meio;
            }
        }

        size_t pos = esq;

        for (size_t j = i; j > pos; j--) {
            v[j] = v[j - 1];
            m->trocas++;
        }

        v[pos] = chave;
    }
}
