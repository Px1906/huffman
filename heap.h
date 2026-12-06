#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>
#include "arvore.h"

// Fila de prioridade implementada com heap mínimo, ordenada pela frequência dos nós.
// Fornece, a cada passo da construção da árvore, os dois nós de menor frequência.
typedef struct {
    NoHuffman **itens;  // vetor do heap: filhos de i em 2i+1 e 2i+2
    int tamanho;
    int capacidade;
} HeapMin;

void heap_iniciar(HeapMin *h, int capacidade);
void heap_liberar(HeapMin *h);  // libera só o vetor, não os nós

void       heap_inserir(HeapMin *h, NoHuffman *no);   // O(log k)
NoHuffman *heap_remover_min(HeapMin *h);              // O(log k); NULL se vazio
int        heap_tamanho(const HeapMin *h);

// Teste: cada pai tem frequência menor ou igual à dos filhos.
bool heap_validar(const HeapMin *h);

#endif
