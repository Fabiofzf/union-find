#include "union_find.h"

#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int ler_nao_negativo(int *valor)
{
    int caractere;
    do {
        caractere = getchar();
    } while (isspace(caractere));

    if (caractere == '+') {
        caractere = getchar();
    }
    if (caractere < '0' || caractere > '9') {
        return 0;
    }

    int numero = 0;
    do {
        int digito = caractere - '0';
        if (numero > (INT_MAX - digito) / 10) {
            return 0;
        }
        numero = numero * 10 + digito;
        caractere = getchar();
    } while (caractere >= '0' && caractere <= '9');

    if (caractere != EOF && !isspace(caractere)) {
        return 0;
    }

    *valor = numero;
    return 1;
}

static int processar_entrada(UnionFind *uf, int total_ligacoes)
{
    int a, b;

    for (int i = 0; i < total_ligacoes; i++) {
        if (!ler_nao_negativo(&a) || !ler_nao_negativo(&b) || uf_unir(uf, a, b) < 0) {
            fputs("Ligação inválida.\n", stderr);
            return EXIT_FAILURE;
        }
        printf("%d\n", uf_quantidade_grupos(uf));
    }

    int total_consultas;
    if (!ler_nao_negativo(&total_consultas)) {
        fputs("Quantidade de consultas inválida.\n", stderr);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < total_consultas; i++) {
        if (!ler_nao_negativo(&a) || !ler_nao_negativo(&b)) {
            fputs("Consulta inválida.\n", stderr);
            return EXIT_FAILURE;
        }

        int conectados = uf_conectados(uf, a, b);
        if (conectados < 0) {
            fputs("Consulta inválida.\n", stderr);
            return EXIT_FAILURE;
        }
        puts(conectados ? "sim" : "nao");
    }

    return EXIT_SUCCESS;
}

int main(void)
{
    int total_elementos, total_ligacoes;
    if (!ler_nao_negativo(&total_elementos) || !ler_nao_negativo(&total_ligacoes)) {
        fputs("Quantidade de elementos ou de ligações inválida.\n", stderr);
        return EXIT_FAILURE;
    }

    UnionFind *uf = uf_criar(total_elementos);
    if (uf == NULL) {
        fputs("Não foi possível alocar memória para o Union-Find.\n", stderr);
        return EXIT_FAILURE;
    }

    int resultado = processar_entrada(uf, total_ligacoes);
    uf_destruir(uf);
    return resultado;
}
