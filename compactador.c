#include <stdio.h>
#include <stdlib.h>
#include "compactador.h"
#include "arvore.h"
#include "tabela.h"
#include "bits.h"

int compactar(const char *caminho_original, const char *caminho_compactado) {
    FILE *entrada = fopen(caminho_original, "rb");
    if (entrada == NULL) {
        perror(caminho_original);
        return 1;
    }

    // 1. Frequência de cada caractere e quantidade total.
    unsigned long freq[NUM_CARACTERES] = {0};
    unsigned long total = 0;
    int c;
    while ((c = fgetc(entrada)) != EOF) {
        freq[c]++;
        total++;
    }

    // 2. Árvore e tabela de códigos. A tabela é grande (64 KB), por isso static.
    NoHuffman *raiz = arvore_construir(freq);
    static TabelaCodigos tabela;
    tabela_gerar(&tabela, raiz);

    FILE *saida = fopen(caminho_compactado, "wb");
    if (saida == NULL) {
        perror(caminho_compactado);
        fclose(entrada);
        arvore_liberar(raiz);
        return 1;
    }

    // 3. Cabeçalho: 1ª linha com a quantidade, 2ª linha com a árvore.
    fprintf(saida, "%lu\n", total);
    arvore_serializar(raiz, saida);
    fputc('\n', saida);

    // 4. Relê o original e grava o código de cada caractere, empacotado em bytes.
    rewind(entrada);
    EscritorBits escritor;
    escritor_iniciar(&escritor, saida);
    while ((c = fgetc(entrada)) != EOF)
        for (int i = 0; i < tabela.tamanho[c]; i++)
            escritor_gravar_bit(&escritor, tabela.bits[c][i]);
    escritor_finalizar(&escritor);

    fclose(entrada);
    fclose(saida);
    arvore_liberar(raiz);
    return 0;
}

int descompactar(const char *caminho_compactado, const char *caminho_restaurado) {
    FILE *entrada = fopen(caminho_compactado, "rb");
    if (entrada == NULL) {
        perror(caminho_compactado);
        return 1;
    }

    // 1. Quantidade de caracteres (1ª linha) e o '\n' que a termina.
    unsigned long total;
    if (fscanf(entrada, "%lu", &total) != 1 || fgetc(entrada) != '\n') {
        fprintf(stderr, "%s: cabeçalho inválido\n", caminho_compactado);
        fclose(entrada);
        return 1;
    }

    // 2. Árvore (2ª linha) e o '\n' que a termina. Arquivo vazio não tem árvore.
    NoHuffman *raiz = NULL;
    if (total > 0) {
        raiz = arvore_desserializar(entrada);
        if (raiz == NULL) {
            fprintf(stderr, "%s: árvore inválida\n", caminho_compactado);
            fclose(entrada);
            return 1;
        }
    }
    if (fgetc(entrada) != '\n') {
        fprintf(stderr, "%s: árvore inválida\n", caminho_compactado);
        fclose(entrada);
        arvore_liberar(raiz);
        return 1;
    }

    FILE *saida = fopen(caminho_restaurado, "wb");
    if (saida == NULL) {
        perror(caminho_restaurado);
        fclose(entrada);
        arvore_liberar(raiz);
        return 1;
    }

    // 3. Para cada caractere, desce da raiz seguindo os bits até uma folha.
    // Com uma só folha, a raiz já é folha: cada ocorrência gastou 1 bit ("0").
    LeitorBits leitor;
    leitor_iniciar(&leitor, entrada);
    int erro = 0;
    for (unsigned long k = 0; k < total && !erro; k++) {
        NoHuffman *no = raiz;
        if (arvore_eh_folha(no)) {
            if (leitor_ler_bit(&leitor) < 0)
                erro = 1;
        }
        while (!erro && !arvore_eh_folha(no)) {
            int bit = leitor_ler_bit(&leitor);
            if (bit < 0)
                erro = 1;
            else
                no = (bit == 0) ? no->esq : no->dir;
        }
        if (!erro)
            fputc(no->caractere, saida);
    }
    if (erro)
        fprintf(stderr, "%s: dados codificados terminaram antes do esperado\n", caminho_compactado);

    fclose(entrada);
    fclose(saida);
    arvore_liberar(raiz);
    return erro;
}
