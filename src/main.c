#include "../include/union_find.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ler_nao_negativo(int *valor){

    int caractere;

    do{

        caractere = getchar();

    } while(isspace(caractere));

    if(caractere == '+'){

        caractere = getchar();

    }

    if(caractere < '0' || caractere > '9'){

        return 0;

    }

    int numero = 0;

    do{

        int digito = caractere - '0';

        if(numero > (INT_MAX - digito) / 10){

            return 0;

        }

        numero = numero * 10 + digito;
        caractere = getchar();

    } while(caractere >= '0' && caractere <= '9');

    if(caractere != EOF && !isspace(caractere)){

        return 0;

    }

    *valor = numero;

    return 1;

}

static int processar_entrada(UnionFind *uf, int total_ligacoes){

    int a, b;

    for(int i = 0; i < total_ligacoes; i++){

        if(!ler_nao_negativo(&a) || !ler_nao_negativo(&b) || uf_unir(uf, a, b) < 0){

            fputs("Ligação inválida.\n", stderr);

            return EXIT_FAILURE;

        }

        printf("%d\n", uf_quantidade_grupos(uf));

    }

    int total_consultas;

    if(!ler_nao_negativo(&total_consultas)){

        fputs("Quantidade de consultas inválida.\n", stderr);

        return EXIT_FAILURE;

    }

    for(int i = 0; i < total_consultas; i++){

        if(!ler_nao_negativo(&a) || !ler_nao_negativo(&b)){

            fputs("Consulta inválida.\n", stderr);

            return EXIT_FAILURE;

        }

        int conectados = uf_conectados(uf, a, b);

        if(conectados < 0){

            fputs("Consulta inválida.\n", stderr);

            return EXIT_FAILURE;

        }

        puts(conectados ? "sim" : "nao");

    }

    return EXIT_SUCCESS;

}

static int executar_lote(void){

    int total_elementos, total_ligacoes;

    if(!ler_nao_negativo(&total_elementos) || !ler_nao_negativo(&total_ligacoes)){

        fputs("Quantidade de elementos ou de ligações inválida.\n", stderr);

        return EXIT_FAILURE;

    }

    UnionFind *uf = uf_criar(total_elementos);

    if(uf == NULL){

        fputs("Não foi possível alocar memória para o Union-Find.\n", stderr);

        return EXIT_FAILURE;

    }

    int resultado = processar_entrada(uf, total_ligacoes);
    uf_destruir(uf);

    return resultado;

}

/* O modo interativo valida uma linha inteira por tentativa.
 * O modo por arquivo mantém o formato e o comportamento originais. */
typedef enum{

    LEITURA_OK, LEITURA_FIM, LEITURA_VAZIA, LEITURA_INVALIDA,
    LEITURA_DECIMAL, LEITURA_LIMITE, LEITURA_FALTAM, LEITURA_SOBRAM

} EstadoLeitura;

static int eh_decimal(const char *texto){

    if(*texto == '+' || *texto == '-'){

        texto++;

    }

    int digitos = 0;

    while(isdigit((unsigned char)*texto)){

        digitos = 1;
        texto++;

    }

    if(*texto != '.'){

        return 0;

    }

    texto++;

    while(isdigit((unsigned char)*texto)){

        digitos = 1;
        texto++;

    }

    return digitos && *texto == '\0';

}

static EstadoLeitura ler_linha(int valores[], int esperados){

    char linha[1024];
    size_t tamanho = 0;
    int c, longa = 0, invalida = 0;

    while((c = getchar()) != EOF && c != '\n'){

        if(c == '\0'){

            invalida = 1;

        }

        if(tamanho < sizeof linha - 1){

            linha[tamanho++] = (char)c;

        } else{

            longa = 1;

        }

    }

    if(c == EOF && (ferror(stdin) || tamanho == 0)){

        return LEITURA_FIM;

    }

    if(longa || invalida){

        return LEITURA_INVALIDA;

    }

    linha[tamanho] = '\0';

    int quantidade = 0;
    EstadoLeitura erro = LEITURA_OK;
    char *token = strtok(linha, " \t\r\v\f");

    while(token != NULL){

        if(quantidade >= esperados){

            return LEITURA_SOBRAM;

        }

        char *fim;
        errno = 0;
        long numero = strtol(token, &fim, 10);

        if(fim == token || *fim != '\0'){

            if(erro == LEITURA_OK){

                erro = eh_decimal(token) ? LEITURA_DECIMAL : LEITURA_INVALIDA;

            }

        } else if (errno == ERANGE || numero < INT_MIN || numero > INT_MAX){

            if(erro == LEITURA_OK){

                erro = LEITURA_LIMITE;

            }

        } else{

            valores[quantidade] = (int)numero;

        }

        quantidade++;
        token = strtok(NULL, " \t\r\v\f");

    }

    if(quantidade == 0){

        return LEITURA_VAZIA;

    }

    if(erro != LEITURA_OK){

        return erro;

    }

    return quantidade < esperados ? LEITURA_FALTAM : LEITURA_OK;

}

static void mostrar_erro(EstadoLeitura estado, int esperados){

    switch(estado){

    case LEITURA_VAZIA:
        puts("Entrada inválida,tente novamente");
        break;
    case LEITURA_DECIMAL:
        puts("Entrada inválida,digite apenas números inteiros");
        break;
    case LEITURA_LIMITE:
        puts("Número fora do limite permitido");
        break;
    case LEITURA_FALTAM:
        puts("Entrada inválida,informe dois elementos");
        break;
    case LEITURA_SOBRAM:
        puts(esperados == 2 ? "Entrada inválida,informe apenas dois elementos" :
                              "Entrada inválida,digite um número inteiro");
        break;
    default:
        puts(esperados == 2 ? "Entrada inválida,digite dois números inteiros" :
                              "Entrada inválida,digite um número inteiro");
        break;

    }

    putchar('\n');

}

static int pedir_quantidade(const char *pergunta, int *valor){

    for(;;){

        printf("%s", pergunta);
        fflush(stdout);
        EstadoLeitura estado = ler_linha(valor, 1);

        if(estado == LEITURA_FIM){

            return 0;

        }

        if(estado != LEITURA_OK){

            mostrar_erro(estado, 1);

        } else if (*valor < 0){

            puts("Quantidade inválida,digite um número inteiro não negativo\n");

        } else{

            return 1;

        }

    }

}

static int pedir_par(int consulta, int atual, int total, int quantidade, int par[2]){

    for(;;){

        printf("%s %d de %d: ", consulta ? "Consulta" : "Ligação", atual, total);
        fflush(stdout);
        EstadoLeitura estado = ler_linha(par, 2);

        if(estado == LEITURA_FIM){

            return 0;

        }

        if(estado != LEITURA_OK){

            mostrar_erro(estado, 2);

        } else if (par[0] < 0 || par[0] >= quantidade ||
                   par[1] < 0 || par[1] >= quantidade){

            printf("%s inválida,digite elementos entre 0 e %d\n\n",
                   consulta ? "Consulta" : "Ligação", quantidade - 1);

        } else{

            return 1;

        }

    }

}

static void mostrar_totais(int quantidade, int grupos){

    printf("\nTotal de elementos: %d\nTotal de grupos: %d\n\nPrograma finalizado\n",
           quantidade, grupos);

}

static int executar_interativo(void){

    int quantidade, ligacoes, consultas, par[2];
    UnionFind *uf = NULL;

    if(!pedir_quantidade("Quantos elementos deseja criar? ", &quantidade)){

        goto entrada_encerrada;

    }

    if(quantidade == 0){

        puts("\nNenhum elemento criado");
        mostrar_totais(0, 0);

        return EXIT_SUCCESS;

    }

    uf = uf_criar(quantidade);

    if(uf == NULL){

        puts("\nNão foi possível alocar memória\n\nPrograma finalizado");

        return EXIT_FAILURE;

    }

    printf("\nOs elementos são numerados de 0 a %d\n\n", quantidade - 1);

    if(!pedir_quantidade("Quantas ligações deseja realizar? ", &ligacoes)){

        goto entrada_encerrada;

    }

    if(ligacoes > 0){

        puts("\nLIGAÇÕES:\n\nDigite dois elementos separados por espaço (Ex.: 0 1):\n");

    }

    for(int i = 0; i < ligacoes; i++){

        if(!pedir_par(0, i + 1, ligacoes, quantidade, par)){

            goto entrada_encerrada;

        }

        int uniao = uf_unir(uf, par[0], par[1]);

        if(uniao == 0){

            puts("Os elementos já pertencem ao mesmo grupo");

        }

        printf("Grupos restantes: %d\n\n", uf_quantidade_grupos(uf));

    }

    if(ligacoes == 0){

        putchar('\n');

    }

    puts("CONSULTAS:\n");

    if(!pedir_quantidade("Quantas consultas deseja realizar? ", &consultas)){

        goto entrada_encerrada;

    }

    if(consultas > 0){

        puts("\nDigite dois elementos para verificar a conectividade\n");

    } else{

        putchar('\n');

    }

    for(int i = 0; i < consultas; i++){

        if(i > 0){

            putchar('\n');

        }

        if(!pedir_par(1, i + 1, consultas, quantidade, par)){

            goto entrada_encerrada;

        }

        int conectados = uf_conectados(uf, par[0], par[1]);
        printf("Resultado: %s\n", conectados ? "Conectados" : "Não conectados");

    }

    mostrar_totais(quantidade, uf_quantidade_grupos(uf));
    uf_destruir(uf);

    return EXIT_SUCCESS;

entrada_encerrada:

    uf_destruir(uf);
    puts("\nEntrada encerrada\n\nPrograma finalizado");

    return EXIT_SUCCESS;

}

int main(int argc, char *argv[]){

    if(argc == 1){

        return executar_lote();

    }

    if(argc == 2 && strcmp(argv[1], "--interativo") == 0){

        return executar_interativo();

    }

    fputs("Uso: ./uf [--interativo]\n", stderr);

    return EXIT_FAILURE;

}
