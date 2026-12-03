# Análise Experimental — Algoritmos de Ordenação

## 1. Resumo das Versões Implementadas e Tabela de Resultados

Todos os benchmarks foram compilados com `gcc -Wall -Wextra -std=c11 -O2`, utilizando semente fixa `srand(42)` para entradas aleatórias, cronômetro `clock()` medindo apenas a chamada de ordenação e média aritmética de **5 repetições** por combinação (81 cenários em [`docs/resultados.csv`](resultados.csv)).

Versões medidas:
- Bubble Sort (`src/basicos/bubble.c`): versão otimizada com registro do índice da última troca (`limite = ultima_troca`), encerrando antecipadamente em $O(n)$ quando não há trocas.
- Selection Sort (`src/basicos/selection.c`): versão bidirecional (*Double Selection Sort*), que posiciona o menor e o maior elemento em cada passada.
- Insertion Sort (`src/basicos/insertion.c`): versão com busca binária (*Binary Insertion Sort*) e atalho de melhor caso (`v[i - 1] <= chave`).
- Merge Sort (`src/avancados/merge.c`): alocação única do vetor auxiliar dentro de `mergeSort` com verificação de `malloc` e `free`, e atalho de pré-ordenação (`v[meio] <= v[meio + 1]`).
- Quick Sort (`src/avancados/quick.c`): pivô por mediana de três (`v[esq]`, `v[meio]`, `v[dir]`), particionamento de Hoare e eliminação de recursão de cauda (recursão sempre na menor metade, limitando a pilha a $O(\log n)$).
- Heap Sort (`src/avancados/heap.c`): construção bottom-up e `sift_down` iterativo por deslocamento.

### Tabela-resumo — Entrada Aleatória (tempo médio em ms, comparações e trocas/movimentações) (Feito com IA)

| Algoritmo | $n = 1.000$ | $n = 10.000$ | $n = 50.000$ | $n = 500.000$ | Razão $T(50\text{k})/T(10\text{k})$ | Razão $T(500\text{k})/T(50\text{k})$ |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| **Bubble** | 1,940 ms | 201,011 ms | 6.911,890 ms | — | **34,39×** | — |
| **Selection** | 0,582 ms | 58,939 ms | 1.476,724 ms | — | **25,06×** | — |
| **Insertion** | 0,067 ms | 1,395 ms | 46,981 ms | — | **33,68×** | — |
| **Merge** | 0,053 ms | 0,753 ms | 4,424 ms | 54,242 ms | **5,88×** | **12,26×** |
| **Quick** | 0,048 ms | 0,672 ms | 4,005 ms | 45,981 ms | **5,96×** | **11,48×** |
| **Heap** | 0,056 ms | 0,844 ms | 5,102 ms | 65,354 ms | **6,05×** | **12,81×** |

### Comparação entre Tipos de Entrada em $n = 50.000$ (Feito com IA)

| Algoritmo | Aleatório (ms) | Crescente (ms) | Decrescente (ms) | Comp. (aleat.) | Trocas/Mov. (aleat.) |
| :--- | ---: | ---: | ---: | ---: | ---: |
| **Bubble** | 6.911,890 | 0,040 | 8.757,377 | 1.249.839.470 | 623.377.530 |
| **Selection** | 1.476,724 | 1.477,216 | 217,598 | 1.249.763.147 | 49.985 |
| **Insertion** | 46,981 | 0,055 | 99,729 | 761.224 | 623.377.530 |
| **Merge** | 4,424 | 0,206 | 1,402 | 747.784 | 1.497.100 |
| **Quick** | 4,005 | 0,559 | 0,571 | 1.125.981 | 199.494 |
| **Heap** | 5,102 | 2,900 | 3,163 | 1.409.505 | 737.386 |

---

## 2. Critério de Contagem de Comparações e Trocas/Movimentações 

Em todos os algoritmos, `m->comparacoes` contabiliza exclusivamente comparações entre elementos do vetor (nunca condições de controle de laço como `i < n`). Para `m->trocas`, adotou-se o seguinte critério por algoritmo:

- Bubble Sort: 1 unidade por troca de dois elementos adjacentes (`v[j] ↔ v[j+1]`).
- Selection Sort: 1 unidade por troca efetiva de dois elementos (`trocar()`), executada apenas quando o índice selecionado difere da extremidade (`min_idx != esq` ou `max_idx != dir`).
- Insertion Sort: movimentações — 1 unidade por deslocamento à direita (`v[j] = v[j - 1]`). 
- Merge Sort: movimentações — 1 unidade por cópia de elemento para o vetor auxiliar (`aux[k] = v[k]`) e 1 unidade por cópia de volta para `v` durante a intercalação.
- Quick Sort: 1 unidade por troca efetiva de dois elementos (`trocar()`), tanto na ordenação da mediana de três quanto no particionamento de Hoare.
- Heap Sort: 1 unidade por troca na extração da raiz (`trocar(&v[0], &v[fim])`) e 1 unidade por deslocamento de filho para o pai dentro do `sift_down` iterativo (`v[raiz] = v[filho]`).

---

## 3. Comparação com a Teoria (Feito com IA)

### Crescimento $O(n^2)$ vs. $O(n \log n)$ ao multiplicar $n$ por $5\times$ ($10.000 \to 50.000$)
- Para um algoritmo $O(n^2)$, multiplicar $n$ por 5 deve multiplicar o tempo por aproximadamente $5^2 = 25\times$. Nos dados:
  - **Selection Sort** (aleatório e crescente): **25,06×** e **25,07×**; **Bubble Sort** (decrescente): **24,98×** — confirmação direta do crescimento quadrático.
- Para um algoritmo $O(n \log n)$, multiplicar $n$ por 5 deve multiplicar o tempo por $5 \times \frac{\log_2(50000)}{\log_2(10000)} \approx 5 \times 1,175 \approx 5,88\times$. E de $50.000 \to 500.000$ ($10\times$), espera-se $10 \times \frac{\log_2(500000)}{\log_2(50000)} \approx 12,13\times$. Nos dados aleatórios:
  - **Merge Sort**: **5,88×** (10k→50k) e **12,26×** (50k→500k).
  - **Quick Sort**: **5,96×** (10k→50k) e **11,48×** (50k→500k).
  - **Heap Sort**: **6,05×** (10k→50k) e **12,81×** (50k→500k).

### Insertion Sort em entrada já ordenada (Feito com IA)
Em entrada crescente, o atalho `v[i - 1] <= chave` dispara em todas as iterações: são feitas exatamente $n - 1$ comparações (49.999 para $n = 50.000$) e **0 deslocamentos**, resultando em tempo linear $O(n)$ (0,055 ms em $n = 50.000$, razão $T(50\text{k})/T(10\text{k}) = 4,58\times$).

### Comportamento do Bubble Sort e do Quick Sort nos três tipos de entrada
- **Bubble Sort**: com a otimização do índice da última troca, em entrada **crescente** faz apenas 1 passada ($n - 1$ comparações, 0 trocas, 0,040 ms em $n = 50.000$, razão **5,00×** = $O(n)$). Em entrada **aleatória** (6.911,890 ms) e **decrescente** (8.757,377 ms), cai em $O(n^2)$, com o pior caso (decrescente) fazendo $n(n-1)/2 = 1.249.975.000$ comparações e o mesmo número de trocas.
- **Quick Sort**: como usa **mediana de três** e particionamento de Hoare, entradas **crescentes** e **decrescentes** *não* caem no pior caso $O(n^2)$. Pelo contrário, o pivô escolhido é exatamente a mediana da partição, dividindo o vetor ao meio em todos os níveis: em $n = 50.000$, levou **0,559 ms** (crescente, 0 trocas) e **0,571 ms** (decrescente, 25.002 trocas), cerca de **7× mais rápido** que os 4,005 ms da entrada aleatória.

### Selection Sort vs. Bubble Sort (trocas e tempo)
Em $n = 50.000$ aleatório, ambos realizam praticamente o mesmo número de comparações (~1,25 bilhão), mas o Selection Sort realiza apenas **49.985 trocas** ($\le n - 1$) contra **623.377.530 trocas** do Bubble Sort (mais de 12.400× menos trocas). Como consequência, o Selection Sort é **4,7× mais rápido** que o Bubble Sort nesse cenário (1.476,724 ms vs. 6.911,890 ms).

---

## 4. Resultados que Divergiram da Expectativa Teórica Simples e Hipóteses (Feito com IA)

1. **Bubble Sort aleatório cresceu 34,39× (e não 25×) de $n = 10.000$ para $n = 50.000$**:
   - *Hipótese*: o número de comparações cresceu exatamente $25,01\times$, mas em $n = 10.000$ o vetor ocupa ~40 KB (cabendo próximo à cache L1/L2), enquanto em $n = 50.000$ ocupa ~200 KB (aumentando *cache misses*). Além disso, na entrada aleatória o ramo `if (v[j] > v[j+1])` é imprevisível para o preditor de desvios da CPU (*branch misprediction*), diferente da entrada decrescente, onde o ramo é sempre verdadeiro e a razão cravou em **24,98×**.
2. **Insertion Sort decrescente cresceu 69,89× de $n = 10.000$ para $n = 50.000$, mas ainda foi 15× mais rápido que o Selection Sort em $n = 50.000$**:
   - *Hipótese*: com busca binária, as comparações caem para $O(n \log n)$ (784.464 em $n = 50.000$), restando um laço interno de deslocamento contíguo que o `gcc -O2` otimiza com instruções vetoriais/SIMD (`memmove`). Enquanto $n = 10.000$ cabe inteiramente na cache L1/L2 (1,427 ms), em $n = 50.000$ (200 KB) os deslocamentos contínuos saturam a largura de banda da cache L2/L3, elevando a razão acima de 25×.
3. **Selection Sort bidirecional foi quase 7× mais rápido em entrada decrescente (217,598 ms) do que em aleatória/crescente (1.477 ms)**:
   - *Hipótese*: no laço interno (`if (v[i] < v[min_idx]) ... else if (v[i] > v[max_idx])`), quando o vetor está em ordem decrescente, cada elemento `v[i]` é menor que `v[min_idx]`. Assim, o `else` nunca é executado: o algoritmo faz **metade das comparações** (625 milhões vs. 1,25 bilhão) e com 100% de previsibilidade no preditor de desvios.
4. **Diferença entre Quick, Merge e Heap Sort (todos $O(n \log n)$) em $n = 500.000$ aleatório**:
   - *Dados*: Quick Sort (45,981 ms; 13,05M comp.; 2,43M trocas) < Merge Sort (54,242 ms; 9,16M comp.; 18,27M mov.) < Heap Sort (65,354 ms; 17,40M comp.; 9,02M mov.).
   - *Hipótese*: o Quick Sort vence pela excelente localidade espacial de cache (acessos sequenciais em Hoare) e pouquíssimas trocas. O Merge Sort faz menos comparações, mas copia elementos duas vezes por nível (para `aux` e de volta para `v`). O Heap Sort, apesar de $O(1)$ de memória extra, tem padrão de acesso não sequencial (saltos de `i` para `2*i+1`), gerando mais *cache misses*, além de maior número de comparações.
5. **Merge Sort linear em entrada crescente (2,080 ms em $n = 500.000$)**:
   - *Hipótese*: o atalho `if (v[meio] <= v[meio + 1]) return;` evita completamente a chamada de `intercalar()` quando o vetor já está ordenado, reduzindo o custo para $n - 1$ comparações e 0 movimentações ($O(n)$).
6. **Por que Insertion Sort ainda é usado em ordenações reais mesmo perdendo para Merge/Quick em $n = 1.000$?**
   - Em $n = 1.000$ aleatório, Insertion Sort (0,067 ms) já perde para Quick (0,048 ms) e Merge (0,053 ms). Porém, para subvetores muito pequenos ($n < 16$ a $32$) ou quase ordenados, suas constantes ocultas são mínimas (sem recursão, sem alocação dinâmica e excelente localidade de cache), motivo pelo qual bibliotecas de produção como `std::sort` (Introsort) e Timsort usam Insertion Sort nos casos-base.
