# Ordenação em C — [JOHN CRIST DE CARVALHO SILVA e ERICK GABRIEL DE OLIVEIRA SARAIVA]

**Integrantes:** JOHN CRIST DE CARVALHO SILVA, ERICK GABRIEL DE OLIVEIRA SARAIVA · **Turma:** [CCCT0103]

## Sobre o projeto
Implementação e análise experimental de seis algoritmos de ordenação em C11 — três básicos (Bubble Sort otimizado com índice da última troca, Selection Sort bidirecional e Insertion Sort com busca binária) e três avançados (Merge Sort com atalho de pré-ordenação, Quick Sort com mediana de três/Hoare e Heap Sort bottom-up de Floyd).

## Como compilar e executar
```bash
mingw32-make                   # compila ./sort_main.exe no Windows
.\sort_main.exe 50000          # executa os 6 algoritmos com n = 50000
.\sort_main.exe 50000 quick    # executa apenas o Quick Sort
```

## Testes e ferramentas
`mingw32-make test` · `mingw32-make coverage` · `mingw32-make bench` · `mingw32-make profile` · `mingw32-make cppcheck` · `mingw32-make clean`

## Documentação
- [Análise experimental](docs/analise.md) · [Resultados brutos (CSV)](docs/resultados.csv)
- [Cobertura de código (gcov)](docs/cobertura.md) · [Relatórios gcov](docs/gcov/resumo.txt)
- [Profiling (gprof)](docs/perfil.md) · [Saída bruta gprof](docs/perfil_bruto.txt)
- [Análise estática (cppcheck)](docs/cppcheck.md) · [Uso de IA](docs/uso-ia.md)
- Vídeo de defesa: [[Link do YouTube](https://youtu.be/VEs27xKoFsI)]

## Warnings
Compilado com `-Wall -Wextra -std=c11` sem nenhum warning em todos os alvos (`all`, `test`, `bench`, `coverage`, `profile`).
