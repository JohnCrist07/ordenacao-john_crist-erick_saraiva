# Relatório de Análise Estática (`cppcheck`)

## Verificação Preventiva Realizada
Todo o código em `src/` e `tests/` foi compilado e auditado com flags estritas (`gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow`) e executado sob **AddressSanitizer + UndefinedBehaviorSanitizer** (`-fsanitize=address,undefined`), com **0 erros e 0 warnings**. Verificou-se manualmente:
- Todos os `malloc` (`src/main.c`, `src/bench.c`, `src/avancados/merge.c`, `tests/test_basic.c`) têm verificação de `NULL` e `free` correspondente (sem vazamentos de memória).
- Nenhum acesso fora dos limites de vetor (`n < 2` e `v == NULL` tratados antes de qualquer indexação ou `n - 1`).
- Nenhuma variável não utilizada ou não inicializada.

## Tabela de Apontamentos

| O que foi apontado | O que corrigimos | O que mantivemos (e por quê) |
| Nada foi apontado  | :---             | :---                         |
(docs/cppcheck_bruto.
txt vazio — 0 erros e
0 avisos de warning, 
style, performance ou
portability). 

