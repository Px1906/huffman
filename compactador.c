#include <stdio.h>
#include <stdlib.h>
#include "compactador.h"
#include "arvore.h"
#include "tabela.h"
#include "bits.h"

// TODO compactar:
//  1. ler o arquivo original (em modo binário, "rb") e contar a frequência de cada caractere
//  2. construir a árvore (arvore_construir) e a tabela de códigos (tabela_gerar)
//  3. gravar a 1ª linha (quantidade de caracteres) e a 2ª (árvore serializada + '\n')
//  4. reler o arquivo original e gravar o código de cada caractere com o EscritorBits
//
// TODO descompactar:
//  1. ler a quantidade de caracteres da 1ª linha e o '\n'
//  2. reconstruir a árvore com arvore_desserializar e consumir o '\n' que a segue
//  3. ler bit a bit descendo na árvore (0 = esquerda, 1 = direita); ao chegar numa folha,
//     gravar o caractere e voltar à raiz; parar após a quantidade de caracteres da 1ª linha
//
// Casos de borda (testes/entradas/): arquivo vazio, um único caractere distinto ("aaaaaaa"),
// caracteres '\n', '0' e '1' nas folhas, e arquivos da ordem de megabytes.

int compactar(const char *caminho_original, const char *caminho_compactado) {
    // TODO
    (void)caminho_original; (void)caminho_compactado;
    fprintf(stderr, "compactar: não implementado\n");
    return 1;
}

int descompactar(const char *caminho_compactado, const char *caminho_restaurado) {
    // TODO
    (void)caminho_compactado; (void)caminho_restaurado;
    fprintf(stderr, "descompactar: não implementado\n");
    return 1;
}
