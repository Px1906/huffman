#include <stdio.h>
#include <string.h>
#include "compactador.h"

// Uso:
//   ./huffman -c <arquivo_original> <arquivo_compactado>
//   ./huffman -d <arquivo_compactado> <arquivo_restaurado>

static void uso(const char *programa) {
    fprintf(stderr,
            "Uso:\n"
            "  %s -c <arquivo_original> <arquivo_compactado>\n"
            "  %s -d <arquivo_compactado> <arquivo_restaurado>\n",
            programa, programa);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        uso(argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "-c") == 0)
        return compactar(argv[2], argv[3]);
    if (strcmp(argv[1], "-d") == 0)
        return descompactar(argv[2], argv[3]);

    uso(argv[0]);
    return 1;
}
