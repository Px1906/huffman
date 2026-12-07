#include <string.h>
#include "tabela.h"

// Desce na árvore guardando em caminho[] os bits do percurso (0 = esquerda, 1 = direita).
// Ao chegar numa folha, copia o caminho como código do caractere dela.
static void percorrer(TabelaCodigos *t, const NoHuffman *no,
                      unsigned char caminho[], int profundidade) {
    if (arvore_eh_folha(no)) {
        memcpy(t->bits[no->caractere], caminho, profundidade);
        t->tamanho[no->caractere] = profundidade;
        return;
    }
    caminho[profundidade] = 0;
    percorrer(t, no->esq, caminho, profundidade + 1);
    caminho[profundidade] = 1;
    percorrer(t, no->dir, caminho, profundidade + 1);
}

void tabela_gerar(TabelaCodigos *t, const NoHuffman *raiz) {
    memset(t->tamanho, 0, sizeof(t->tamanho));
    if (raiz == NULL)
        return;

    // Caso especial: árvore com uma só folha (ex.: "aaaaaaa"). O caminho até ela teria
    // tamanho 0, então damos ao caractere o código "0" (1 bit por ocorrência).
    if (arvore_eh_folha(raiz)) {
        t->bits[raiz->caractere][0] = 0;
        t->tamanho[raiz->caractere] = 1;
        return;
    }

    unsigned char caminho[MAX_CODIGO];
    percorrer(t, raiz, caminho, 0);
}
