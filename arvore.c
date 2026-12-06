#include <stdlib.h>
#include "arvore.h"
#include "heap.h"

// TODO: implementar a árvore de Huffman.

NoHuffman *arvore_nova_folha(unsigned char caractere, unsigned long freq) {
    // TODO
    (void)caractere; (void)freq;
    return NULL;
}

NoHuffman *arvore_novo_interno(NoHuffman *esq, NoHuffman *dir) {
    // TODO: freq = esq->freq + dir->freq
    (void)esq; (void)dir;
    return NULL;
}

bool arvore_eh_folha(const NoHuffman *no) {
    return no->esq == NULL && no->dir == NULL;
}

void arvore_liberar(NoHuffman *raiz) {
    // TODO
    (void)raiz;
}

NoHuffman *arvore_construir(const unsigned long freq[NUM_CARACTERES]) {
    // TODO: usar o HeapMin de heap.c
    (void)freq;
    return NULL;
}

void arvore_serializar(const NoHuffman *raiz, FILE *f) {
    // TODO
    (void)raiz; (void)f;
}

NoHuffman *arvore_desserializar(FILE *f) {
    // TODO
    (void)f;
    return NULL;
}
