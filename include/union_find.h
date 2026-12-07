#ifndef UNION_FIND_H
#define UNION_FIND_H

typedef struct UnionFind UnionFind;

/* Cria grupos unitários para os índices de 0 a quantidade - 1 ou retorna NULL em erro. */
UnionFind *uf_criar(int quantidade);

/* Libera o TAD e seus vetores. */
void uf_destruir(UnionFind *uf);

/* Retorna a raiz e comprime o caminho até ela, ou retorna -1 em erro. */
int uf_find(UnionFind *uf, int elemento);

/* Retorna 1 ao unir dois grupos, 0 se já estiverem unidos ou -1 em erro. */
int uf_unir(UnionFind *uf, int a, int b);

/* Retorna 1 se a e b estiverem no mesmo grupo, 0 se não ou -1 em erro. */
int uf_conectados(UnionFind *uf, int a, int b);

/* Retorna a quantidade atual de grupos ou -1 se o TAD for NULL. */
int uf_quantidade_grupos(const UnionFind *uf);

#endif
