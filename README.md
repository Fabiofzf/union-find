# Union-Find — Conjuntos disjuntos

| Nome | Fábio de Souza Ferraz Filho |
| --- | --- |
| Matrícula | 20250018539 |
| Disciplina | Estrutura de Dados 1 |
| Algoritmo | Union-Find (conjuntos disjuntos)|

## Vídeo da apresentação

https://youtu.be/Oy4qrcrcUiI

## Sobre o algoritmo

Cada elemento começa em seu próprio grupo. Ao ligar dois grupos distintos, a raiz do menor passa a apontar para a raiz do maior. A operação `uf_find` redireciona os elementos visitados para a raiz, encurtando o caminho para as próximas buscas. Ligações repetidas ou entre elementos do mesmo grupo preservam a contagem.

O TAD usa `O(N)` de memória e a inicialização leva `O(N)` de tempo. Depois da inicialização, as uniões e as consultas custam `O(α(N))` em tempo amortizado por operação, onde `α` é a inversa da função de Ackermann.

## Compilar e executar

Na raiz do repositório, compile com GCC:

```bash
gcc -Wall -Wextra -std=c11 src/main.c src/union_find.c -o uf
```

Os dois arquivos em `src/` usam o caminho relativo `../include/union_find.h` para localizar o cabeçalho.

O comando `make` também gera o executável `uf`.

## Modo interativo

Para executar o programa com instruções no terminal:

```bash
./uf --interativo
```

O programa solicita a quantidade de elementos, a quantidade de ligações, cada par de elementos e, por fim, a quantidade de consultas e seus pares.

Após cada ligação, informa quantos grupos restam. Após cada consulta, informa se os elementos estão conectados.

Os elementos são numerados de `0` a `N-1`.

Em caso de entrada inválida, o programa apresenta uma mensagem de erro e solicita uma nova tentativa, sem contabilizar a entrada inválida ou interromper a execução.

O programa realiza as seguintes validações:

- Números negativos.
- Números decimais.
- Caracteres inválidos.
- Entradas vazias.
- Números fora do limite permitido.
- Elementos inexistentes.
- Quantidade incorreta de elementos por ligação ou consulta.

Ligações entre elementos do mesmo grupo não alteram a quantidade de grupos.

É possível informar zero ligações ou zero consultas. Caso sejam informados zero elementos, o programa apresenta os totais zerados e finaliza.

O programa também trata falhas de alocação de memória e o encerramento da entrada.

Ao final de uma execução completa, são apresentados o total de elementos e o total de grupos restantes.

## Modo normal

Para utilizar o formato original, sem mensagens explicativas, execute:

```bash
./uf
```

Também é possível redirecionar um arquivo de texto:

```bash
./uf < tests/01-normal-entrada.txt
```

## Formato da entrada no modo normal

1. Na primeira linha, escreva `N M`, onde `N` é o número de elementos e `M` é o número de ligações.
2. Nas `M` linhas seguintes, escreva um par `a b` por linha para ligar os elementos `a` e `b`.
3. Na próxima linha, escreva `Q`, o número de consultas.
4. Nas `Q` linhas seguintes, escreva um par `x y` por linha para verificar se os elementos estão no mesmo grupo.

Use números inteiros não negativos. Se `M` ou `Q` for zero, pule os pares daquela etapa.

Para `N = 0`, use `M = 0` e `Q = 0`.

Em caso de entrada inválida ou falha de alocação no modo normal, o programa informa o erro e termina com código diferente de zero.

## Formato da saída

No modo normal, após cada ligação, o programa imprime o número de grupos em uma linha.

Depois, imprime `sim` para cada consulta em que os elementos estão no mesmo grupo e `nao` quando estão em grupos diferentes.

No modo interativo, são apresentadas mensagens explicativas para cada operação.

## Exemplo

As cinco ligações deste exemplo correspondem à sequência demonstrada nos diagramas da apresentação. Em seguida, são realizadas três consultas de conectividade.

Entrada:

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

Saída esperada no modo normal:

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

## Testes

O projeto possui quatro testes, sendo dois para o modo normal e dois para o modo interativo.

Para executar todos os testes:

```bash
make test
```

Para executar individualmente:

### Modo normal

```bash
./uf < tests/01-normal-entrada.txt
./uf < tests/02-normal-entrada.txt
```

### Modo interativo

```bash
./uf --interativo < tests/03-interativo-entrada.txt
./uf --interativo < tests/04-interativo-entrada.txt
```

Cada teste possui um arquivo de entrada e um arquivo com a saída esperada. O Makefile compara automaticamente a saída produzida pelo programa com a saída esperada.

## Referências

- Robert Sedgewick e Kevin Wayne. *Algorithms*, 4ª ed., [seção 1.5, Union-Find](https://www.cs.princeton.edu/courses/archive/spring26/cos226/lectures/15UnionFind.pdf).
- cp-algorithms. [Disjoint Set Union](https://cp-algorithms.com/data_structures/disjoint_set_union.html).
