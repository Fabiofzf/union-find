# Union-Find em C

| | |
| --- | --- |
| Nome | Fábio de Souza Ferraz Filho |
| Matrícula | 20250018539 |
| Disciplina | Estrutura de Dados 1 |
| Algoritmo | Union-Find (conjuntos disjuntos), com união por tamanho e compressão de caminho |

Cada elemento começa em seu próprio grupo. Ao ligar dois grupos distintos, a raiz do menor passa a apontar para a raiz do maior. A operação `uf_find` redireciona os elementos visitados para a raiz, encurtando o caminho para as próximas buscas. Ligações repetidas ou entre elementos do mesmo grupo preservam a contagem.

O TAD usa `O(N)` de memória e a inicialização leva `O(N)` de tempo. Depois da inicialização, as uniões e as consultas custam `O(α(N))` em tempo amortizado por operação, onde `α` é a inversa da função de Ackermann. [cp-algorithms, Disjoint Set Union](https://cp-algorithms.com/data_structures/disjoint_set_union.html)

## Compilar e executar

Na raiz do repositório, compile com GCC.

```sh
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/union_find.c -o uf
```

O comando `make` também gera o executável `uf`. Após compilar, utilize o modo interativo para receber instruções no terminal:

```sh
./uf --interativo
```

O programa solicita a quantidade de elementos, a quantidade de ligações, cada par de elementos e, por fim, a quantidade de consultas e seus pares. Após cada ligação, informa quantos grupos restam; após cada consulta, informa se os elementos estão conectados. Os elementos são numerados de `0` a `N-1`. Em caso de entrada inválida, encerra com uma mensagem de erro.

Para utilizar o formato original, sem mensagens explicativas, execute `./uf` ou redirecione um arquivo de texto:

```sh
./uf < tests/01-normal-entrada.txt
```

Para comparar as saídas dos exemplos em `tests/` com os arquivos esperados, execute `make test`.

## Formato da entrada

1. Na primeira linha, escreva `N M`, onde `N` é o número de elementos e `M` é o número de ligações. Os elementos são numerados de `0` a `N-1`.
2. Nas `M` linhas seguintes, escreva um par `a b` por linha para ligar os elementos `a` e `b`.
3. Na próxima linha, escreva `Q`, o número de consultas.
4. Nas `Q` linhas seguintes, escreva um par `x y` por linha para perguntar se `x` e `y` estão no mesmo grupo.

Use números inteiros não negativos. Se `M` ou `Q` for zero, pule os pares daquela etapa. Para `N = 0`, use `M = 0` e `Q = 0`. Em caso de entrada inválida ou falha de alocação, o programa informa o erro na saída de erro padrão e termina com código diferente de zero.

## Formato da saída

No modo original (sem `--interativo`), após cada ligação, o programa imprime o número de grupos em uma linha. Depois, imprime `sim` para cada consulta em que os elementos estão no mesmo grupo e `nao` quando estão em grupos diferentes.

## Exemplo

Entrada

```text
8 5
0 1
2 3
1 3
4 5
0 3
3
0 2
4 6
6 7
```

Saída esperada

```text
7
6
5
4
4
sim
nao
nao
```

## Referências

- Robert Sedgewick e Kevin Wayne. *Algorithms*, 4ª ed., [seção 1.5, Union-Find](https://www.cs.princeton.edu/courses/archive/spring26/cos226/lectures/15UnionFind.pdf).
- cp-algorithms. [Disjoint Set Union](https://cp-algorithms.com/data_structures/disjoint_set_union.html).
