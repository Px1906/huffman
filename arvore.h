#ifndef ARVORE_H
#define ARVORE_H

#include <stdio.h>
#include <stdbool.h>

#define NUM_CARACTERES 256  // um caractere por byte

// Nó da árvore de Huffman. Caracteres só nas folhas; nó interno guarda a soma das frequências.
// Convenção: aresta à esquerda = bit 0, à direita = bit 1.
typedef struct NoHuffman {
    unsigned char caractere;      // válido só nas folhas
    unsigned long freq;
    struct NoHuffman *esq, *dir;  // NULL nas folhas
} NoHuffman;

NoHuffman *arvore_nova_folha(unsigned char caractere, unsigned long freq);
NoHuffman *arvore_novo_interno(NoHuffman *esq, NoHuffman *dir);
bool       arvore_eh_folha(const NoHuffman *no);
void       arvore_liberar(NoHuffman *raiz);

// Estratégia gulosa: coloca uma folha por caractere com freq > 0 no heap mínimo
// e une sempre os dois nós de menor frequência até restar um.
// Devolve NULL se não houver caracteres (arquivo vazio).
NoHuffman *arvore_construir(const unsigned long freq[NUM_CARACTERES]);

// Pré-ordem: nó interno -> '0'; folha -> '1' seguido do caractere que ela armazena.
void       arvore_serializar(const NoHuffman *raiz, FILE *f);

// Reconstrução recursiva, lendo caractere a caractere (fgetc), nunca com fgets:
// o caractere de uma folha pode ser '\n', '0' ou '1'. Devolve NULL se o arquivo acabar antes.
NoHuffman *arvore_desserializar(FILE *f);

#endif
