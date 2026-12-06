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
