# Instruções para o Claude Code

Trabalho acadêmico (Construção e Análise de Algoritmos, Unifor): compactador de arquivos de texto em C com codificação de Huffman (`./huffman -c` / `./huffman -d`). O uso de IA precisa ser declarado num PDF incluído no ZIP de entrega, com todos os prompts e respostas.

## Registro de prompts

**Encerrado em 2026-12-06 a pedido do aluno** (o compactador ficou pronto no Prompt 4). Não registre novos prompts em `docs/prompts_ia.md`, a menos que o aluno peça de novo. O formato abaixo fica só como referência.

Formato usado (cada prompt era acrescentado como nova entrada ao final de `docs/prompts_ia.md`):

- número sequencial (`## Prompt N`), data (AAAA-MM-DD), ferramenta e modelo exato usado;
- `### Prompt`: o prompt do usuário **na íntegra**, como citação (anexos indicados entre colchetes);
- `### Resposta da IA (na íntegra)`: o texto da resposta final, **idêntico** ao enviado ao usuário (fora de citação, para preservar listas e blocos de código);
- `### Ações executadas`: lista do que foi feito (leituras, comandos, arquivos criados/alterados);
- arquivos afetados e commit resultante, quando houver.

Não reescreva nem apague entradas anteriores. Escreva em português.

O registro fica só em Markdown (sem conversão para LaTeX); o aluno exporta para PDF na hora da entrega.

## Código

O código do compactador é de autoria do aluno: a arguição é eliminatória e ele precisa explicar qualquer linha. Não implemente a lógica (`heap.c`, `arvore.c`, `tabela.c`, `bits.c`, `compactador.c`) sem pedido explícito; prefira explicar e apontar o problema.

Restrições do enunciado: sem bibliotecas prontas de fila de prioridade, árvores ou compressão; bits empacotados em bytes (nunca `'0'`/`'1'` como texto); formato do arquivo exatamente como em `compactador.h`; a árvore é lida caractere a caractere, nunca com `fgets`.
