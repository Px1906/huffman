#ifndef TABELA_H
#define TABELA_H

#include "arvore.h"

#define MAX_CODIGO 256  // código mais longo possível: árvore degenerada com 256 folhas

// Tabela de códigos: associa cada caractere ao seu código binário, para a compactação.
typedef struct {
    unsigned char bits[NUM_CARACTERES][MAX_CODIGO];  // bits[c][i] = i-ésimo bit (0 ou 1) do código de c
    int tamanho[NUM_CARACTERES];                     // 0 = caractere ausente no arquivo
} TabelaCodigos;

// Percorre a árvore acumulando 0 à esquerda e 1 à direita até cada folha.
// Árvore com uma só folha (ex.: "aaaaaaa"): é preciso decidir o código desse caractere.
void tabela_gerar(TabelaCodigos *t, const NoHuffman *raiz);

#endif
