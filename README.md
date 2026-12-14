# Trabalho Prático I - Projeto e Análise de Algoritmos

Aluno: Paulo Celso dos Santos Júnior

Compara o tempo de 9 algoritmos de ordenação (Bubble Sort, Bubble Sort melhorado, Quick Sort com pivô
no primeiro e no central, Insertion, Shell, Selection, Heap e Merge Sort) em vetores crescentes,
decrescentes e aleatórios, com n de 1000 até 100000.

## Estrutura

- `algoritmos/`: um arquivo `.c` por algoritmo e o `algoritmos.h`
- `medir.c`: mede os tempos e grava `resultados/tempos.csv`
- `graficos.py`: lê o CSV e gera os gráficos e as tabelas
- `Makefile` e `executar.sh`: compilação e execução
- `resultados/`: criada pela execução

## Requisitos

gcc, make, python3 e matplotlib (`pip install matplotlib`).

## Como executar

    ./executar.sh            # rodada completa
    ./executar.sh --rapido   # n de 1000 a 5000, só para conferir

## Resultados

- `resultados/tempos.csv`: os 3 tempos e a média de cada algoritmo, entrada e n
- `resultados/graficos/`: os 15 gráficos em PNG
- `resultados/tabela_<entrada>.csv`: médias em segundos, para o relatório

A rodada completa leva cerca de 1h30.

## Decisões de medição

- 1 execução de aquecimento (descartada) e 3 medidas; o tempo do ponto é a média.
- Cronômetro com `CLOCK_MONOTONIC`, que tem mais resolução que `clock()`.
- `srand(n)` antes de cada vetor aleatório, então a entrada de cada n é sempre a mesma.
- A medição roda numa thread com pilha de 512 MB, porque o Quick Sort recursivo chega a cerca de
  100000 níveis de recursão no pior caso.
- A cópia do vetor original e a conferência do resultado ficam fora do cronômetro.
