#ifndef BITS_H
#define BITS_H

#include <stdio.h>

// Empacotamento de bits em bytes: 8 bits por byte, começando pelo bit mais significativo.
// O texto codificado nunca é gravado como caracteres '0' e '1'.

typedef struct {
    FILE *f;
    unsigned char byte;  // byte em montagem
    int qtd;             // bits já colocados em byte (0 a 7)
} EscritorBits;

void escritor_iniciar(EscritorBits *e, FILE *f);
void escritor_gravar_bit(EscritorBits *e, int bit);
// Grava o último byte incompleto, preenchendo os bits restantes com zero.
void escritor_finalizar(EscritorBits *e);

typedef struct {
    FILE *f;
    unsigned char byte;  // último byte lido
    int restantes;       // bits de byte ainda não consumidos
} LeitorBits;

void leitor_iniciar(LeitorBits *l, FILE *f);
// Devolve 0 ou 1, ou -1 se o arquivo acabar.
int  leitor_ler_bit(LeitorBits *l);

#endif
