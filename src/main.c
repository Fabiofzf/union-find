#include "union_find.h"

#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static int processar_entrada(UnionFind *uf, int total_ligacoes, int interativo)
{
    int a, b;

    if (interativo && total_ligacoes > 0) {
        puts("\n--- Ligações ---");
        puts("Digite dois elementos separados por espaço (ex.: 0 1).");
    }

    for (int i = 0; i < total_ligacoes; i++) {
        if (interativo) {
            printf("Ligação %d de %d: ", i + 1, total_ligacoes);
            fflush(stdout);
        }
        if (!ler_nao_negativo(&a) || !ler_nao_negativo(&b)) {
            fputs("Ligação inválida.\n", stderr);
            return EXIT_FAILURE;
        }
        int uniao = uf_unir(uf, a, b);
        if (uniao < 0) {
            fputs("Ligação inválida.\n", stderr);
            return EXIT_FAILURE;
        }
        if (interativo) {
            if (uniao == 0) {
                puts("Os elementos já pertencem ao mesmo grupo.");
            }
            printf("Grupos restantes: %d\n", uf_quantidade_grupos(uf));
        } else {
            printf("%d\n", uf_quantidade_grupos(uf));
        }
    }

    int total_consultas;
    if (interativo) {
        printf("\nQuantas consultas de conectividade deseja fazer? ");
        fflush(stdout);
    }
    if (!ler_nao_negativo(&total_consultas)) {
        fputs("Quantidade de consultas inválida.\n", stderr);
        return EXIT_FAILURE;
    }

    if (interativo && total_consultas > 0) {
        puts("\n--- Consultas ---");
        puts("Digite os dois elementos que deseja comparar (ex.: 0 2).");
    }
    for (int i = 0; i < total_consultas; i++) {
        if (interativo) {
            printf("Consulta %d de %d: ", i + 1, total_consultas);
            fflush(stdout);
        }
        if (!ler_nao_negativo(&a) || !ler_nao_negativo(&b)) {
            fputs("Consulta inválida.\n", stderr);
            return EXIT_FAILURE;
        }

        int conectados = uf_conectados(uf, a, b);
        if (conectados < 0) {
            fputs("Consulta inválida.\n", stderr);
            return EXIT_FAILURE;
        }
        if (interativo) {
            printf("Os elementos %d e %d %s conectados.\n", a, b,
                   conectados ? "estão" : "não estão");
        } else {
            puts(conectados ? "sim" : "nao");
        }
    }

    if (interativo) {
        printf("\nFim da execução. Total de grupos: %d\n", uf_quantidade_grupos(uf));
    }
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[])
{
    int interativo = 0;
    if (argc == 2 && strcmp(argv[1], "--interativo") == 0) {
        interativo = 1;
    } else if (argc != 1) {
        fputs("Uso: ./uf [--interativo]\n", stderr);
        return EXIT_FAILURE;
    }

    int total_elementos, total_ligacoes;
    if (interativo) {
        puts("=== UNION-FIND | Conjuntos disjuntos ===");
        printf("Quantos elementos deseja criar? ");
        fflush(stdout);
    }
    if (!ler_nao_negativo(&total_elementos)) {
        fputs("Quantidade de elementos inválida.\n", stderr);
        return EXIT_FAILURE;
    }
    if (interativo) {
        if (total_elementos > 0) {
            printf("Os elementos são numerados de 0 a %d.\n", total_elementos - 1);
        } else {
            puts("Nenhum elemento. Informe zero ligações e zero consultas.");
        }
        printf("Quantas ligações deseja realizar? ");
        fflush(stdout);
    }
    if (!ler_nao_negativo(&total_ligacoes)) {
        fputs("Quantidade de elementos ou de ligações inválida.\n", stderr);
        return EXIT_FAILURE;
    }

    UnionFind *uf = uf_criar(total_elementos);
    if (uf == NULL) {
        fputs("Não foi possível alocar memória para o Union-Find.\n", stderr);
        return EXIT_FAILURE;
    }

    int resultado = processar_entrada(uf, total_ligacoes, interativo);
    uf_destruir(uf);
    return resultado;
}
