# Relatório de Cobertura de Código (`gcov`) (Feito com IA)

Comando executado: `make coverage` (compilação com `-Wall -Wextra -std=c11 --coverage -g -O0`, executando `tests/test_basic.c` sobre todos os seis algoritmos).

## Cobertura por Arquivo

| Arquivo | Linhas executadas | Cobertura de linhas | Linhas `#####` (não executadas) e motivo |
| :--- | :---: | :---: | :--- |
| `src/basicos/bubble.c` | 15 de 15 | **100,00%** | Nenhuma |
| `src/basicos/selection.c` | 29 de 29 | **100,00%** | Nenhuma |
| `src/basicos/insertion.c` | 22 de 22 | **100,00%** | Nenhuma |
| `src/avancados/merge.c` | 37 de 39 | **94,87%** | Linhas 66–67 (`fprintf` + `return` dentro de `if (aux == NULL)`): bloco defensivo de falha de alocação do `malloc`, que não ocorre em execuções normais com memória disponível. |
| `src/avancados/quick.c` | 43 de 43 | **100,00%** | Nenhuma |
| `src/avancados/heap.c` | 31 de 31 | **100,00%** | Nenhuma |
| **Total (6 arquivos)** | **177 de 179** | **98,88%** | **Meta ≥ 70% superada com folga.** |

## Observações
- Os arquivos detalhados linha a linha (`.gcov`) e o resumo gerado pelo `gcov` estão versionados em [`docs/gcov/`](gcov/).
- Os testes em `tests/test_basic.c` cobrem vetores aleatórios, ordenados, invertidos, com duplicatas, negativos, `n = 0`, `n = 1`, `n = 2` (ordenado e invertido), todos iguais e vetores grandes (`n = 10.000`), além de validação exata de métricas.
