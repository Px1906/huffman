#include "bits.h"

void escritor_iniciar(EscritorBits *e, FILE *f) {
    e->f = f;
    e->byte = 0;
    e->qtd = 0;
}

// Empurra o bit para a direita do byte em montagem; com 8 bits, grava o byte.
// Assim o primeiro bit gravado acaba no bit mais significativo.
void escritor_gravar_bit(EscritorBits *e, int bit) {
    e->byte = (unsigned char)((e->byte << 1) | (bit & 1));
    e->qtd++;
    if (e->qtd == 8) {
        fputc(e->byte, e->f);
        e->byte = 0;
        e->qtd = 0;
    }
}

// Se sobrou um byte incompleto, desloca os bits para a esquerda (completando com zeros) e grava.
void escritor_finalizar(EscritorBits *e) {
    if (e->qtd > 0) {
        e->byte = (unsigned char)(e->byte << (8 - e->qtd));
        fputc(e->byte, e->f);
        e->byte = 0;
        e->qtd = 0;
    }
}

void leitor_iniciar(LeitorBits *l, FILE *f) {
    l->f = f;
    l->byte = 0;
    l->restantes = 0;
}

// Quando o byte atual acaba, lê o próximo. Devolve os bits do mais para o menos significativo.
int leitor_ler_bit(LeitorBits *l) {
    if (l->restantes == 0) {
        int c = fgetc(l->f);
        if (c == EOF)
            return -1;
        l->byte = (unsigned char)c;
        l->restantes = 8;
    }
    l->restantes--;
    return (l->byte >> l->restantes) & 1;
}
