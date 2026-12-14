ZIP = trabalho01_PAA_PauloCelsodosSantosJunior.zip

medir: medir.c algoritmos/*.c algoritmos/algoritmos.h
	gcc -std=c17 -O2 -Wall -Wextra -pthread -o medir medir.c algoritmos/*.c

limpar:
	rm -f medir

# zip só com o código fonte, sem o executável
entrega:
	rm -f $(ZIP)
	zip -r $(ZIP) algoritmos medir.c graficos.py Makefile executar.sh README.md resultados $(wildcard relatorio)

.PHONY: limpar entrega
