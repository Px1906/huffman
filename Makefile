CC = gcc
CFLAGS = -Wall -Wextra -O2

FONTES = main.c compactador.c arvore.c heap.c tabela.c bits.c
CABECALHOS = compactador.h arvore.h heap.h tabela.h bits.h

huffman: $(FONTES) $(CABECALHOS)
	$(CC) $(CFLAGS) $(FONTES) -o huffman

# Compacta e descompacta os arquivos de testes/entradas/ e confere com cmp
test: huffman
	bash testes/testar.sh

# ZIP de entrega no AVA: código-fonte em C (+ docs/prompts_ia.pdf, se já exportado)
entrega:
	rm -f entrega.zip
	zip -j entrega.zip $(FONTES) $(CABECALHOS) Makefile
	@if [ -f docs/prompts_ia.pdf ]; then zip -j entrega.zip docs/prompts_ia.pdf; \
	else echo "AVISO: exporte docs/prompts_ia.md para docs/prompts_ia.pdf e rode make entrega de novo"; fi

clean:
	rm -f huffman entrega.zip
	rm -rf testes/saida

.PHONY: test entrega clean
