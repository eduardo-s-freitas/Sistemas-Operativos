#!/bin/bash
# Script para testar pesquisa concorrente com diferentes números de processos
# Usage: ./concurrentSearch.sh

# Palavra-chave a procurar
KEYWORD="praia"

# Caminho para o cliente
DCLIENT="./bin/dclient"

# Testes com diferentes números de processos concorrentes
for n in 1 2 5 10 20
do
    echo "==============================="
    echo "Teste com $n processos concorrentes"
    echo "Comando: $DCLIENT -s \"$KEYWORD\" $n"
    /usr/bin/time -f "Tempo: %E" $DCLIENT -s "$KEYWORD" "$n"
    echo "==============================="
    echo
done
