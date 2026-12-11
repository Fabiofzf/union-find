#include "../include/union_find.h"

#include <stdint.h>
#include <stdlib.h>

struct UnionFind{

    int quantidade;
    int grupos;
    int *pais;
    int *tamanhos;

};

UnionFind *uf_criar(int quantidade){

    if(quantidade < 0 || (uintmax_t)quantidade > SIZE_MAX / sizeof(int)){

        return NULL;

    }

    UnionFind *uf = malloc(sizeof *uf);

    if(uf == NULL){

        return NULL;

    }

    uf->quantidade = quantidade;
    uf->grupos = quantidade;
    uf->pais = NULL;
    uf->tamanhos = NULL;

    if(quantidade == 0){

        return uf;

    }

    uf->pais = malloc((size_t)quantidade * sizeof *uf->pais);
    uf->tamanhos = malloc((size_t)quantidade * sizeof *uf->tamanhos);

    if(uf->pais == NULL || uf->tamanhos == NULL){

        uf_destruir(uf);

        return NULL;

    }

    for(int elemento = 0; elemento < quantidade; elemento++){

        uf->pais[elemento] = elemento;
        uf->tamanhos[elemento] = 1;

    }

    return uf;

}

void uf_destruir(UnionFind *uf){

    if(uf != NULL){

        free(uf->pais);
        free(uf->tamanhos);
        free(uf);

    }

}

int uf_find(UnionFind *uf, int elemento){

    if(uf == NULL || elemento < 0 || elemento >= uf->quantidade){

        return -1;

    }

    int raiz = elemento;

    while(uf->pais[raiz] != raiz){

        raiz = uf->pais[raiz];

    }

    while(elemento != raiz){

        int pai = uf->pais[elemento];
        uf->pais[elemento] = raiz;
        elemento = pai;

    }

    return raiz;

}

int uf_unir(UnionFind *uf, int a, int b){

    int raiz_a = uf_find(uf, a);
    int raiz_b = uf_find(uf, b);

    if(raiz_a < 0 || raiz_b < 0){

        return -1;

    }

    if(raiz_a == raiz_b){

        return 0;

    }

    if(uf->tamanhos[raiz_a] < uf->tamanhos[raiz_b]){

        int temporaria = raiz_a;
        raiz_a = raiz_b;
        raiz_b = temporaria;

    }

    uf->pais[raiz_b] = raiz_a;
    uf->tamanhos[raiz_a] += uf->tamanhos[raiz_b];
    uf->grupos--;

    return 1;

}

int uf_quantidade_grupos(const UnionFind *uf){

    if(uf == NULL){

        return -1;

    }

    return uf->grupos;

}

int uf_conectados(UnionFind *uf, int a, int b){

    int raiz_a = uf_find(uf, a);
    int raiz_b = uf_find(uf, b);

    if(raiz_a < 0 || raiz_b < 0){

        return -1;

    }

    return raiz_a == raiz_b;

}
