#include "bits.h"

// TODO: implementar a escrita e a leitura bit a bit.

void escritor_iniciar(EscritorBits *e, FILE *f) {
    e->f = f;
    e->byte = 0;
    e->qtd = 0;
}

void escritor_gravar_bit(EscritorBits *e, int bit) {
    // TODO
    (void)e; (void)bit;
}

void escritor_finalizar(EscritorBits *e) {
    // TODO
    (void)e;
}

void leitor_iniciar(LeitorBits *l, FILE *f) {
    l->f = f;
    l->byte = 0;
    l->restantes = 0;
}

int leitor_ler_bit(LeitorBits *l) {
    // TODO
    (void)l;
    return -1;
}
