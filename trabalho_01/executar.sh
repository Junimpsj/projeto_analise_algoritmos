#!/bin/bash
# Compila, mede e gera os gráficos. Use --rapido para uma rodada curta de teste.
set -e
cd "$(dirname "$0")"

python3 -c "import matplotlib" 2>/dev/null || { echo "Falta o matplotlib: pip install matplotlib"; exit 1; }

make
if [ "$1" = "--rapido" ]; then ./medir rapido; else ./medir; fi
python3 graficos.py