#ifndef COMPACTADOR_H
#define COMPACTADOR_H

// Formato do arquivo compactado (exatamente como no enunciado):
//   1ª linha: quantidade de caracteres do arquivo original, em decimal, seguida de '\n'
//   2ª linha: árvore serializada em pré-ordem, seguida de '\n'
//   a partir da 3ª linha: texto codificado, bits empacotados em bytes (MSB primeiro, sobra com zero)

// Devolvem 0 em caso de sucesso e um valor diferente de 0 em caso de erro.
int compactar(const char *caminho_original, const char *caminho_compactado);
int descompactar(const char *caminho_compactado, const char *caminho_restaurado);

#endif
