#include <stdlib.h>
#include "arvore.h"
#include "heap.h"

NoHuffman *arvore_nova_folha(unsigned char caractere, unsigned long freq) {
    NoHuffman *no = malloc(sizeof(NoHuffman));
    if (no == NULL)
        return NULL;
    no->caractere = caractere;
    no->freq = freq;
    no->esq = NULL;
    no->dir = NULL;
    return no;
}

NoHuffman *arvore_novo_interno(NoHuffman *esq, NoHuffman *dir) {
    NoHuffman *no = malloc(sizeof(NoHuffman));
    if (no == NULL)
        return NULL;
    no->caractere = 0;  // não usado em nó interno
    no->freq = esq->freq + dir->freq;
    no->esq = esq;
    no->dir = dir;
    return no;
}

bool arvore_eh_folha(const NoHuffman *no) {
    return no->esq == NULL && no->dir == NULL;
}

// Pós-ordem: libera os filhos antes do pai.
void arvore_liberar(NoHuffman *raiz) {
    if (raiz == NULL)
        return;
    arvore_liberar(raiz->esq);
    arvore_liberar(raiz->dir);
    free(raiz);
}

NoHuffman *arvore_construir(const unsigned long freq[NUM_CARACTERES]) {
    HeapMin h;
    heap_iniciar(&h, NUM_CARACTERES);

    // Uma folha para cada caractere que aparece no arquivo.
    for (int c = 0; c < NUM_CARACTERES; c++)
        if (freq[c] > 0)
            heap_inserir(&h, arvore_nova_folha((unsigned char)c, freq[c]));

    if (heap_tamanho(&h) == 0) {  // arquivo vazio
        heap_liberar(&h);
        return NULL;
    }

    // Escolha gulosa: une os dois de menor frequência até sobrar só a raiz.
    while (heap_tamanho(&h) > 1) {
        NoHuffman *a = heap_remover_min(&h);
        NoHuffman *b = heap_remover_min(&h);
        heap_inserir(&h, arvore_novo_interno(a, b));
    }

    NoHuffman *raiz = heap_remover_min(&h);
    heap_liberar(&h);
    return raiz;
}

// Pré-ordem: '0' para nó interno; '1' seguido do caractere para folha.
void arvore_serializar(const NoHuffman *raiz, FILE *f) {
    if (raiz == NULL)
        return;
    if (arvore_eh_folha(raiz)) {
        fputc('1', f);
        fputc(raiz->caractere, f);
    } else {
        fputc('0', f);
        arvore_serializar(raiz->esq, f);
        arvore_serializar(raiz->dir, f);
    }
}

// Lê na mesma ordem em que foi gravado. Usa fgetc porque o caractere de uma
// folha pode ser '\n', '0' ou '1', e só a posição diz o que ele significa.
NoHuffman *arvore_desserializar(FILE *f) {
    int marca = fgetc(f);
    if (marca == '1') {
        int c = fgetc(f);
        if (c == EOF)
            return NULL;
        return arvore_nova_folha((unsigned char)c, 0);
    }
    if (marca == '0') {
        NoHuffman *esq = arvore_desserializar(f);
        if (esq == NULL)
            return NULL;
        NoHuffman *dir = arvore_desserializar(f);
        if (dir == NULL) {
            arvore_liberar(esq);
            return NULL;
        }
        return arvore_novo_interno(esq, dir);
    }
    return NULL;  // EOF ou marca inválida
}
