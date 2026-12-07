CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -Wall -Wextra -std=c11

FONTES = src/main.c src/union_find.c

.PHONY: all test clean

all: uf

uf: $(FONTES) include/union_find.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(FONTES) $(LDFLAGS) $(LDLIBS) -o $@

test: uf
	@set -e; \
	saida=$$(mktemp); \
	trap 'rm -f "$$saida"' EXIT; \
	for entrada in tests/*-normal-entrada.txt; do \
		esperada=$${entrada%-entrada.txt}-saida.txt; \
		./uf < "$$entrada" > "$$saida"; \
		diff -u "$$esperada" "$$saida"; \
		printf '%s OK (normal)\n' "$$entrada"; \
	done; \
	for entrada in tests/*-interativo-entrada.txt; do \
		esperada=$${entrada%-entrada.txt}-saida.txt; \
		./uf --interativo < "$$entrada" > "$$saida"; \
		diff -u "$$esperada" "$$saida"; \
		printf '%s OK (interativo)\n' "$$entrada"; \
	done

clean:
	rm -f uf
