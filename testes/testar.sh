#!/usr/bin/env bash
# Compacta e descompacta cada arquivo de testes/entradas/ (e um arquivo grande gerado aqui)
# e confere com cmp se o restaurado é idêntico ao original.
# Uso (a partir da raiz do projeto):  make test   ou   bash testes/testar.sh

set -u
cd "$(dirname "$0")/.."

PROG=./huffman
SAIDA=testes/saida
mkdir -p "$SAIDA"

# Arquivo grande (~6,9 MB), gerado em vez de versionado
GRANDE="$SAIDA/grande.txt"
[ -f "$GRANDE" ] || seq 1 1000000 > "$GRANDE"

falhas=0
printf '%-20s %12s %12s %8s  %s\n' arquivo original compactado razao resultado
for orig in testes/entradas/* "$GRANDE"; do
    nome=$(basename "$orig")
    comp="$SAIDA/$nome.huf"
    rest="$SAIDA/$nome.restaurado"
    rm -f "$comp" "$rest"

    if "$PROG" -c "$orig" "$comp" && "$PROG" -d "$comp" "$rest" && cmp -s "$orig" "$rest"; then
        resultado=OK
    else
        resultado=FALHOU
        falhas=$((falhas + 1))
    fi

    t_orig=$(stat -c %s "$orig")
    t_comp=$( [ -f "$comp" ] && stat -c %s "$comp" || echo 0 )
    razao=$(awk -v a="$t_comp" -v b="$t_orig" 'BEGIN { if (b > 0) printf "%.1f%%", 100 * a / b; else print "-" }')
    printf '%-20s %12s %12s %8s  %s\n' "$nome" "$t_orig" "$t_comp" "$razao" "$resultado"
done

echo
if [ "$falhas" -eq 0 ]; then
    echo "Todos os testes passaram."
else
    echo "$falhas teste(s) falharam."
    exit 1
fi
