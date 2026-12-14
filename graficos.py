# Lê resultados/tempos.csv e gera os gráficos e as tabelas em resultados/.
import csv
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ENTRADAS = ["crescente", "decrescente", "aleatoria"]
NOME_ENTRADA = {"crescente": "Crescente", "decrescente": "Decrescente", "aleatoria": "Aleatório"}
ALGORITMOS = ["Bubble Sort", "Bubble Sort melhorado", "Quick Sort (pivô primeiro)",
              "Quick Sort (pivô central)", "Insertion Sort", "Shell Sort", "Selection Sort",
              "Heap Sort", "Merge Sort"]
MARCADORES = ["o", "s", "^"]

# cada algoritmo tem sempre a mesma cor e o mesmo marcador
cores = plt.rcParams["axes.prop_cycle"].by_key()["color"]
ESTILO = {a: (cores[i % len(cores)], MARCADORES[i % 3]) for i, a in enumerate(ALGORITMOS)}


IDS = ["bubble", "bubble_melhorado", "quick_primeiro", "quick_central", "insertion", "shell",
       "selection", "heap", "merge"]


# dados[(algoritmo, entrada)] = {n: média}
dados = {}
with open("resultados/tempos.csv") as f:
    for linha in csv.DictReader(f):
        dados.setdefault((linha["algoritmo"], linha["entrada"]), {})[int(linha["n"])] = float(linha["media"])
tamanhos = sorted(dados[(ALGORITMOS[0], ENTRADAS[0])])
pasta = "resultados/graficos"
os.makedirs(pasta, exist_ok=True)


def grafico(curvas, titulo, arquivo):
    # curvas: lista de (rótulo, valores por n, cor, marcador)
    plt.figure(figsize=(10, 5))
    for rotulo, valores, cor, marcador in curvas:
        plt.plot(tamanhos, valores, marker=marcador, color=cor, label=rotulo)
    plt.title(titulo)
    plt.xlabel("Tamanho da entrada (n)")
    plt.ylabel("Tempo (segundos)")
    plt.xticks(tamanhos, rotation=35)
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    plt.savefig(f"{pasta}/{arquivo}.png", dpi=150)
    plt.close()


def valores(alg, ent):
    return [dados[(alg, ent)][n] for n in tamanhos]


# 1. um gráfico por algoritmo, comparando os tipos de entrada
for alg, id_alg in zip(ALGORITMOS, IDS):
    curvas = [(NOME_ENTRADA[e], valores(alg, e), c, m)
              for e, c, m in zip(ENTRADAS, cores, MARCADORES)]
    grafico(curvas, f"{alg} - comparação dos tipos de entrada", f"algoritmo_{id_alg}")

# 2 e 3. um gráfico por entrada com todos os algoritmos, e outro só com os rápidos
for ent in ENTRADAS:
    curvas = [(a, valores(a, ent), *ESTILO[a]) for a in ALGORITMOS]
    grafico(curvas, f"Comparação dos algoritmos - entrada {ent}", f"entrada_{ent}")
    rapidos = [c for c in curvas if c[1][-1] < 1]
    grafico(rapidos, f"Comparação dos algoritmos - entrada {ent} (detalhe)", f"entrada_{ent}_detalhe")

    # tabela: n nas linhas, algoritmos nas colunas
    with open(f"resultados/tabela_{ent}.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["n"] + ALGORITMOS)
        for n in tamanhos:
            w.writerow([n] + [f"{dados[(a, ent)][n]:.6f}" for a in ALGORITMOS])
