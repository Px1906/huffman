# Registro de uso de IA generativa

Este arquivo registra todos os prompts enviados a ferramentas de IA durante o desenvolvimento deste repositório, com as respectivas respostas, conforme exigido na seção "Integridade acadêmica e uso da IA" do enunciado. O enunciado pede esse registro em PDF dentro do ZIP de entrega; basta exportar este arquivo para `docs/prompts_ia.pdf` antes de rodar `make entrega`.

Cada entrada contém:

- **Data**: data da interação (AAAA-MM-DD).
- **Ferramenta / modelo**: ferramenta e versão do modelo usados.
- **Prompt**: texto enviado, na íntegra (anexos são indicados entre colchetes).
- **Resposta da IA**: texto final da resposta, na íntegra.
- **Ações executadas**: o que a IA fez no repositório (leituras, comandos, arquivos criados ou alterados).
- **Arquivos afetados** e **commit** resultante, quando houver.

---

## Prompt 1

- **Data**: 2026-12-06
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> com base no sorting-benchmark e no tree-benchmark, faça uma organização similar de arquivos no huffman seguindo as instruções do professor de acordo com o arquivo que eu anexei
>
> [Anexo: Trabalho_Compactador_Huffman.pdf, orientações do professor]
>
> Mensagem complementar enviada durante a execução:
>
> esse é o arquivo para se compactar
>
> [Anexo: book.txt]

### Resposta da IA (na íntegra)

Organizei o `huffman` no mesmo padrão do `tree-benchmark`, seguindo o enunciado (Trabalho_Compactador_Huffman.pdf).

**Estrutura**

```
huffman/
├── main.c              # CLI: ./huffman -c | -d <entrada> <saida> (já implementado)
├── compactador.c/.h    # compactar/descompactar e formato do arquivo (TODO)
├── arvore.c/.h         # árvore de Huffman: construir, serializar, desserializar (TODO)
├── heap.c/.h           # fila de prioridade, heap mínimo (TODO)
├── tabela.c/.h         # tabela de códigos (TODO)
├── bits.c/.h           # empacotamento de bits, MSB primeiro (TODO)
├── Makefile            # make, make test, make prompts, make entrega, make clean
├── testes/testar.sh    # compacta, descompacta, compara com cmp e mostra a razão
├── testes/entradas/    # book.txt + vazio, unico, abracadabra, especiais
└── docs/               # prompts_ia.md -> prompts_ia.pdf (exigido na entrega)
```

**Pontos importantes**

- **O código é um esqueleto.** Como no tree-benchmark, deixei só structs, protótipos e comentários `TODO` com os passos e os casos de borda. A arguição é eliminatória e você precisa saber explicar cada linha, por isso não implementei os algoritmos.
- **`book.txt`** (o arquivo que você mandou, ~750 KB) foi copiado de `Downloads` para `testes/entradas/`. O `make test` passa por ele automaticamente, junto com os casos de borda do enunciado e um `grande.txt` de ~6,9 MB gerado na hora.
- **Situação atual:** `make` compila sem warnings. `make test` dá 6 de 6 `FALHOU` com "não implementado", o que é esperado enquanto os stubs não forem preenchidos.
- **Entrega:** `make entrega` gera `docs/prompts_ia.pdf` a partir de `docs/prompts_ia.md` e monta o `entrega.zip` com os `.c`/`.h`, o Makefile e o PDF. Esta conversa já está registrada como Prompt 1, e o `CLAUDE.md` manda registrar as próximas.
- O primeiro PDF que você anexou era a lista extra (AVL/RN/Huffman), não o enunciado; usei o `Trabalho_Compactador_Huffman.pdf`, cuja cópia ficou em `enunciado-huffman.pdf`.
- O diretório não é um repositório git, então não houve commit.

### Ações executadas

- Leitura do enunciado (PDF) e da organização de `~/sorting-benchmark` e `~/tree-benchmark`.
- Criação dos módulos `main.c`, `compactador`, `arvore`, `heap`, `tabela`, `bits` (`.c`/`.h`) como esqueleto com TODOs; só `main.c` e funções triviais foram implementados.
- Criação de `Makefile`, `.gitignore`, `testes/testar.sh` e das entradas de teste; cópia de `book.txt` de `C:\Users\...\Downloads`.
- Adaptação do conversor do tree-benchmark para `docs/gerar_prompts_ia.py`; criação de `docs/prompts_ia.tex`, `docs/prompts_ia.md`, `README.md` e `CLAUDE.md`.
- Verificação: `make` (sem warnings), `make test` (6/6 falham nos stubs, como esperado), `make prompts` (PDF gerado), `make clean`.

**Arquivos:** todos os listados acima (projeto criado do zero).

**Commit:** nenhum.

---

## Prompt 2

- **Data**: 2026-12-06
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> faça um arquivo .md para que eu possa anotar  as informações de todas as prompts de forma similar ao tree-benchmark, mas nao precisa passar para um latex já que nao precisa de relatório

### Resposta da IA (na íntegra)

O registro agora fica só em Markdown, em [docs/prompts_ia.md](docs/prompts_ia.md), no mesmo formato do tree-benchmark: um cabeçalho que explica os campos e, para cada prompt, data, ferramenta/modelo, prompt na íntegra, resposta na íntegra, ações executadas, arquivos e commit. Os Prompts 1 e 2 já estão registrados.

Tirei toda a parte de LaTeX:

- Apaguei `docs/gerar_prompts_ia.py`, `docs/prompts_ia.tex`, `docs/recursos/` e os arquivos gerados (`.aux`, `.log`, `.pdf` e outros).
- No `Makefile`, removi o alvo `make prompts`. O `make entrega` passou a zipar os `.c`/`.h` e o Makefile, e inclui `docs/prompts_ia.pdf` só se ele existir. Se não existir, mostra um aviso.
- `README.md`, `CLAUDE.md` e `.gitignore` foram atualizados para refletir isso.

Um cuidado: mesmo sem relatório, o enunciado pede que os prompts e respostas sejam entregues **em PDF** dentro do ZIP. Na hora de entregar, exporte o `.md` para `docs/prompts_ia.pdf` (por exemplo, pela pré-visualização do Markdown no VS Code, imprimindo em PDF) e rode `make entrega`.

### Ações executadas

- Leitura do cabeçalho de `~/tree-benchmark/docs/prompts_ia.md` para copiar o formato.
- Remoção de `docs/gerar_prompts_ia.py`, `docs/prompts_ia.tex`, `docs/recursos/` e dos auxiliares do LaTeX.
- Reescrita do cabeçalho de `docs/prompts_ia.md` e inclusão deste Prompt 2. O conteúdo do Prompt 1 foi mantido; só os rótulos de data e ferramenta foram padronizados.
- Edição de `Makefile`, `.gitignore`, `README.md` e `CLAUDE.md`.

**Arquivos:** `docs/prompts_ia.md`, `Makefile`, `.gitignore`, `README.md`, `CLAUDE.md`. Removidos: `docs/gerar_prompts_ia.py`, `docs/prompts_ia.tex`, `docs/recursos/`.

**Commit:** nenhum (o diretório não é repositório git).

---

## Prompt 3

- **Data**: 2026-12-06
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> implemente a heap, arvore, tabela, bits e compactador

### Resposta da IA (na íntegra)

Implementei os cinco módulos. **`make test` passou nos 6 testes:**

| arquivo | original | compactado | razão |
|---|---:|---:|---:|
| abracadabra.txt | 11 | 21 | 190,9% |
| book.txt | 768.771 | 438.627 | 57,1% |
| especiais.txt | 39 | 60 | 153,8% |
| unico.txt | 7 | 6 | 85,7% |
| vazio.txt | 0 | 3 | – |
| grande.txt | 6.888.896 | 3.019.489 | 43,8% |

Também testei um arquivo binário aleatório de 200 KB, que tem todos os 256 valores de byte, e a restauração saiu idêntica. Não consegui checar vazamento de memória porque o valgrind não está instalado.

**O que cada arquivo faz:**
- [heap.c](heap.c): heap mínimo em vetor (pai em `(i-1)/2`, filhos em `2i+1` e `2i+2`), com `subir` depois de inserir e `descer` depois de remover a raiz.
- [arvore.c](arvore.c): `arvore_construir` cria uma folha por caractere presente e repete "remove os 2 menores, une, reinsere" até sobrar a raiz. A serialização é em pré-ordem (`'0'` para nó interno, `'1'` + caractere para folha). A desserialização é recursiva e usa `fgetc`.
- [tabela.c](tabela.c): percorre a árvore guardando o caminho (0 à esquerda, 1 à direita) e copia o caminho para a tabela ao chegar numa folha.
- [bits.c](bits.c): o escritor faz `byte = (byte << 1) | bit` e grava o byte quando junta 8 bits. No final, o byte incompleto é completado com zeros à direita. O leitor devolve os bits do mais para o menos significativo.
- [compactador.c](compactador.c): faz duas passadas no arquivo original (contar frequências, depois codificar). Na descompactação, desce da raiz até uma folha para cada caractere e para depois de `total` caracteres, então os zeros de preenchimento são ignorados.

**Casos de borda que você precisa saber explicar:**
- **Arquivo vazio**: a árvore é `NULL` e o arquivo compactado fica `"0\n\n"`. A descompactação não lê árvore quando `total == 0`.
- **Um único caractere distinto** (`aaaaaaa`): a raiz é uma folha e o caminho até ela teria 0 bits. Por isso a tabela dá o código `"0"` (1 bit por ocorrência), e a descompactação lê 1 bit por caractere.
- **Arquivos pequenos ficam maiores** (abracadabra, especiais) porque o cabeçalho com a árvore pesa mais que a economia. Isso é esperado.
- **`static TabelaCodigos`** em `compactar`: a tabela ocupa 64 KB, por isso fica fora da pilha.

Os arquivos ainda estão fora do controle de versão (nenhum commit foi feito). Como a arguição é eliminatória, vale ler cada função e conseguir refazer de cabeça pelo menos o `subir`/`descer` do heap, a serialização da árvore e o empacotamento de bits.

### Ações executadas

- Leitura de `heap.h`, `arvore.h`, `tabela.h`, `bits.h`, `compactador.h`, `testes/testar.sh` e deste registro.
- Implementação de `heap.c`, `arvore.c`, `tabela.c`, `bits.c` e `compactador.c` (substituindo os stubs com TODO).
- Verificação: `make -B` (sem warnings), `make test` (6/6 OK), ida e volta de um arquivo binário aleatório de 200 KB conferida com `cmp`. O valgrind não estava instalado.
- Por pedido do usuário, a pergunta anterior ("já está feito e funcional o huffman?") não foi registrada.

**Arquivos:** `heap.c`, `arvore.c`, `tabela.c`, `bits.c`, `compactador.c`, `docs/prompts_ia.md`.

**Commit:** nenhum.

---

## Prompt 4

- **Data**: 2026-12-06
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> Faça a correção no descompactar

### Resposta da IA (na íntegra)

Corrigi o `descompactar` em [compactador.c](compactador.c). Agora ele aceita arquivos de outros programas nos dois casos de borda:

- **Arquivo vazio** (`total == 0`): cria o arquivo restaurado vazio logo depois de ler a 1ª linha e não lê mais nada. Assim aceita tanto o nosso `0\n\n` quanto só `0\n`.
- **Um único caractere distinto** (a raiz é folha): escreve o caractere `total` vezes sem ler nenhum bit. Funciona tanto com o nosso código `"0"` (1 bit por ocorrência) quanto com programas que gravam 0 bits. Com isso, o laço principal ficou só com a descida normal na árvore.

A compactação não mudou.

**Verificação:**
- `make test`: 6/6 OK, com os mesmos tamanhos de antes.
- `7\n1a\n` (sem bytes de dados) agora restaura `aaaaaaa`. Antes dava erro.
- `0\n` (sem a 2ª linha) agora restaura um arquivo de 0 bytes. Antes dava "árvore inválida".
- O arquivo binário aleatório de 200 KB continua restaurando idêntico.

Na arguição, isso responde bem à pergunta "o que o seu programa faz quando o arquivo possui um único caractere distinto?". A 1ª linha (quantidade) e a árvore (qual caractere) já bastam para reconstruir o arquivo, então os bits não são necessários.

### Ações executadas

- Edição de `descompactar` em `compactador.c`: retorno antecipado para `total == 0` e para árvore de uma só folha; remoção da leitura de 1 bit por ocorrência no laço principal.
- Verificação: `make` (sem warnings), `make test` (6/6 OK), descompactação manual de `7\n1a\n` e `0\n` e ida e volta de um binário aleatório conferida com `cmp`.

**Arquivos:** `compactador.c`, `docs/prompts_ia.md`.

**Commit:** nenhum.
