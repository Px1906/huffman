# Compactador de Huffman

Compactador de arquivos de texto em C usando a **codificação de Huffman**: fila de prioridade com heap mínimo, construção gulosa da árvore, tabela de códigos livres de prefixo, bits empacotados em bytes e serialização recursiva da árvore.

## Uso

```bash
make                                              # compila o ./huffman
./huffman -c <arquivo_original> <arquivo_compactado>
./huffman -d <arquivo_compactado> <arquivo_restaurado>
cmp <arquivo_original> <arquivo_restaurado>       # sem saída = arquivos idênticos
```

## Formato do arquivo compactado

| Parte                  | Conteúdo                                                                                                 |
|------------------------|----------------------------------------------------------------------------------------------------------|
| 1ª linha               | quantidade de caracteres do arquivo original, em decimal, seguida de `\n`                                |
| 2ª linha               | árvore em pré-ordem, seguida de `\n`: nó interno = `0`; folha = `1` seguido do caractere que ela armazena |
| a partir da 3ª linha   | texto codificado, 8 bits por byte, a partir do bit mais significativo; sobra do último byte = zeros       |

O caractere de uma folha pode ser `\n`, `0` ou `1`, então a árvore é lida caractere a caractere, de forma recursiva, e nunca com `fgets`. A quantidade de caracteres da 1ª linha diz quando parar de decodificar, e assim os bits de preenchimento do último byte são ignorados.

## Estrutura

```
.
├── main.c              # interface de linha de comando (-c / -d)
├── compactador.c / .h  # compactar e descompactar: leitura, escrita e formato do arquivo
├── arvore.c / .h       # árvore de Huffman: construção gulosa, serialização e desserialização
├── heap.c / .h         # fila de prioridade (heap mínimo) de nós da árvore
├── tabela.c / .h       # tabela de códigos: caractere -> código binário
├── bits.c / .h         # empacotamento e leitura de bits em bytes
├── Makefile
├── testes/
│   ├── testar.sh       # compacta, descompacta e confere com cmp
│   └── entradas/       # book.txt (arquivo do professor) e casos de borda
└── docs/
    └── prompts_ia.md   # registro de todos os prompts de IA e respostas
```

## Testes

```bash
make test
```

Para cada arquivo de `testes/entradas/` e para um arquivo grande gerado na hora (`seq 1 1000000`, cerca de 6,9 MB), o script compacta, descompacta e confere com `cmp`. Ele mostra o tamanho original, o compactado e a razão entre os dois. Os arquivos gerados ficam em `testes/saida/`, que não é versionada.

Casos de borda cobertos, conforme o enunciado:

| Arquivo           | Caso                                                         |
|-------------------|--------------------------------------------------------------|
| `vazio.txt`       | arquivo vazio                                                |
| `unico.txt`       | um único caractere distinto (`aaaaaaa`): árvore com uma folha |
| `abracadabra.txt` | exemplo do enunciado (11 caracteres)                         |
| `especiais.txt`   | `\n`, `0` e `1` como caracteres das folhas                   |
| `book.txt`        | arquivo a ser compactado fornecido pelo professor (~750 KB, texto de *Far from the Madding Crowd*) |
| `grande.txt`      | arquivo da ordem de megabytes (gerado pelo script)           |

## Entrega

```bash
make entrega   # gera entrega.zip (fontes .c/.h, Makefile e docs/prompts_ia.pdf, se existir)
```

Requer `zip`. O enunciado pede os prompts em PDF: antes de entregar, exporte `docs/prompts_ia.md` para `docs/prompts_ia.pdf` (por exemplo, abrindo a pré-visualização do Markdown no VS Code e imprimindo em PDF). O ZIP vai para o AVA antes da apresentação.

## Uso de IA

Todos os prompts enviados a ferramentas de IA durante o desenvolvimento, com as respectivas respostas, estão registrados em [docs/prompts_ia.md](docs/prompts_ia.md) e devem ser exportados para PDF e incluídos no ZIP de entrega.
