# Relatório de Profiling (`gprof`)

## 1. Execução Padrão (`make profile`, $N = 50.000$, todos os algoritmos)

Compilado com `gcc -Wall -Wextra -std=c11 -pg -g -O0` (sem `-O2`, para evitar *inlining* de funções pelo compilador). A saída completa está em [`docs/perfil_bruto.txt`](perfil_bruto.txt).

### Flat Profile ($N = 50.000$)

```text
Each sample counts as 0.01 seconds.
  %   cumulative   self              self     total           
 time   seconds   seconds    calls   s/call   s/call  name    
 72.25      6.42     6.42        1     6.42     6.42  bubbleSort
 17.24      7.95     1.53        1     1.53     1.53  selectionSort
 10.26      8.86     0.91        1     0.91     0.91  insertionSort
  0.11      8.87     0.01    74999     0.00     0.00  sift_down
  0.11      8.88     0.01        1     0.01     0.01  merge_sort_rec
  0.11      8.89     0.01        1     0.01     0.01  quick_sort_rec
  0.00      8.89     0.00   199494     0.00     0.00  trocar (quick.c)
  0.00      8.89     0.00    49999     0.00     0.00  trocar (heap.c)
  0.00      8.89     0.00    49985     0.00     0.00  trocar (selection.c)
  0.00      8.89     0.00    35627     0.00     0.00  intercalar
```

## 2. Análise Isolada de Algoritmo Avançado (`make profile N=2000000 ALG=quick`)

Para observar um algoritmo $O(n \log n)$ acima da resolução de amostragem do `gprof`, executou-se o Quick Sort isoladamente com $n = 2.000.000$:

```text
Each sample counts as 0.01 seconds.
  %   cumulative   self              self     total           
 time   seconds   seconds    calls  ms/call  ms/call  name    
 87.57      0.28     0.28        1   280.24   300.26  quick_sort_rec
  6.26      0.30     0.02 10950571     0.00     0.00  trocar
```

## 3. Interpretação
- **Quais funções dominam o tempo?** Em $N = 50.000$, os três algoritmos quadráticos concentram **99,75%** do tempo total de CPU: `bubbleSort` (72,25%, 6,42 s), `selectionSort` (17,24%, 1,53 s) e `insertionSort` (10,26%, 0,91 s). Isso bate integralmente com a teoria: algoritmos $O(n^2)$ fazem ordens de grandeza mais trabalho que algoritmos $O(n \log n)$ para $n = 50.000$.
- **Por que o `gprof` quase não "enxerga" o Quick Sort (e Merge/Heap) com $n = 50.000$?** O `gprof` funciona por amostragem estatística a cada **10 ms** (0,01 s). Com $n = 50.000$, `quickSort` executou em ~7 ms, `heapSort` em ~9 ms e `mergeSort` em ~10 ms — ou seja, no limite ou abaixo de 1 única amostra, resultando em 0,01 s (0,11%) ou 0,00 s no *flat profile*. Ao aumentar $N$ para `2000000` com `ALG=quick`, o algoritmo acumulou ~0,30 s (30 amostras), evidenciando claramente que `quick_sort_rec` (87,57%) e `trocar` (6,26%, com 10,95 milhões de chamadas) concentram o tempo.
- **Sobre `calls = 1` em `merge_sort_rec` e `quick_sort_rec`**: no *flat profile*, o `gprof` conta apenas chamadas externas à recursão; as chamadas recursivas aparecem separadamente no *call graph* (no formato `1+N`).
