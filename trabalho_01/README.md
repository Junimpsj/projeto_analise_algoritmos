# Trabalho Prático I - Projeto e Análise de Algoritmos

Compara o tempo de 9 algoritmos de ordenação em vetores crescentes, decrescentes e aleatórios, com n de 1000 até 100000.

## Sobre o trabalho

Algoritmos comparados: Bubble Sort, Bubble Sort melhorado, Quick Sort com pivô no primeiro e no central, Insertion Sort, Shell Sort, Selection Sort, Heap Sort e Merge Sort.

## Conteúdo

- [`algoritmos/`](algoritmos/): um arquivo `.c` por algoritmo e o `algoritmos.h`
- [`medir.c`](medir.c): mede os tempos e grava `resultados/tempos.csv`
- [`graficos.py`](graficos.py): lê o CSV e gera os gráficos e as tabelas
- [`Makefile`](Makefile) e [`executar.sh`](executar.sh): compilação e execução
- [`relatorio/`](relatorio/): relatório em PDF com a análise completa
- `resultados/`: criada pela execução

## Como executar

A partir da pasta `trabalho_01/`:

```bash
./executar.sh            # rodada completa, cerca de 1h30
./executar.sh --rapido   # n de 1000 a 5000, só para conferir
```

## Resultados

- `resultados/tempos.csv`: os 3 tempos e a média de cada algoritmo, entrada e n
- `resultados/graficos/`: os 15 gráficos em PNG
- `resultados/tabela_<entrada>.csv`: médias em segundos, para o relatório

## Requisitos

- gcc e make
- Python 3 com matplotlib (`pip install matplotlib`)
