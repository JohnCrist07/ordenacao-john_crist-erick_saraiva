/* src/basicos/bubble.c
 *  Implementação do algoritmo de ordenação bubble sort.
 */
#include <stddef.h>
#include "../algoritmos.h"

void bubbleSort(int v[], int n, Metricas *m) {
    if (v == NULL || n < 2) {
        return;
    }

    size_t limite = (size_t)n - 1;

    while (limite > 0) {
        size_t ultima_troca = 0;

        for (size_t j = 0; j < limite; j++) {
            m->comparacoes++;

            if (v[j] > v[j + 1]) {
                int temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;

                m->trocas++;
                ultima_troca = j;
            }
        }

        limite = ultima_troca;
    }
}
