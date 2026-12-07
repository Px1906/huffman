#include <stdlib.h>
#include "heap.h"

// Heap mínimo guardado num vetor: o pai de i fica em (i-1)/2 e os filhos em 2i+1 e 2i+2.
// A raiz (itens[0]) é sempre o nó de menor frequência.

static void trocar(NoHuffman **a, NoHuffman **b) {
    NoHuffman *tmp = *a;
    *a = *b;
    *b = tmp;
}

// Sobe o elemento da posição i enquanto ele for menor que o pai.
static void subir(HeapMin *h, int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (h->itens[pai]->freq <= h->itens[i]->freq)
            break;
        trocar(&h->itens[pai], &h->itens[i]);
        i = pai;
    }
}

// Desce o elemento da posição i enquanto algum filho for menor que ele.
static void descer(HeapMin *h, int i) {
    while (1) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int menor = i;
        if (esq < h->tamanho && h->itens[esq]->freq < h->itens[menor]->freq)
            menor = esq;
        if (dir < h->tamanho && h->itens[dir]->freq < h->itens[menor]->freq)
            menor = dir;
        if (menor == i)
            break;
        trocar(&h->itens[i], &h->itens[menor]);
        i = menor;
    }
}

void heap_iniciar(HeapMin *h, int capacidade) {
    h->itens = malloc(capacidade * sizeof(NoHuffman *));
    h->tamanho = 0;
    h->capacidade = capacidade;
}

void heap_liberar(HeapMin *h) {
    free(h->itens);
    h->itens = NULL;
    h->tamanho = 0;
    h->capacidade = 0;
}

void heap_inserir(HeapMin *h, NoHuffman *no) {
    if (h->tamanho == h->capacidade)
        return;  // não acontece: a capacidade é o número de folhas (no máximo 256)
    h->itens[h->tamanho] = no;  // coloca no fim...
    subir(h, h->tamanho);       // ...e sobe até a posição correta
    h->tamanho++;
}

NoHuffman *heap_remover_min(HeapMin *h) {
    if (h->tamanho == 0)
        return NULL;
    NoHuffman *min = h->itens[0];
    h->tamanho--;
    h->itens[0] = h->itens[h->tamanho];  // o último vai para a raiz...
    descer(h, 0);                        // ...e desce até a posição correta
    return min;
}

int heap_tamanho(const HeapMin *h) {
    return h->tamanho;
}

bool heap_validar(const HeapMin *h) {
    for (int i = 1; i < h->tamanho; i++)
        if (h->itens[(i - 1) / 2]->freq > h->itens[i]->freq)
            return false;
    return true;
}
