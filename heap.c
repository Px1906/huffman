#include <stdlib.h>
#include "heap.h"

// TODO: implementar o heap mínimo (subir após inserir, descer após remover).

void heap_iniciar(HeapMin *h, int capacidade) {
    h->itens = NULL;
    h->tamanho = 0;
    h->capacidade = capacidade;
    // TODO: alocar h->itens
}

void heap_liberar(HeapMin *h) {
    // TODO
    (void)h;
}

void heap_inserir(HeapMin *h, NoHuffman *no) {
    // TODO
    (void)h; (void)no;
}

NoHuffman *heap_remover_min(HeapMin *h) {
    // TODO
    (void)h;
    return NULL;
}

int heap_tamanho(const HeapMin *h) {
    return h->tamanho;
}

bool heap_validar(const HeapMin *h) {
    // TODO
    (void)h;
    return false;
}
