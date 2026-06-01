# CI1238 - Otimização / INFO7070 - Tópicos Especiais I
## Segundo Trabalho Prático
*20 de maio de 2026*

---

## 1 Introdução

O trabalho consiste em modelar e implementar, por **Branch & Bound**, o problema **Leilão virtual**, descrito na Seção 2.

A resolução do problema — ou seja, a descrição do problema, da modelagem e da implementação — deve estar em um texto claro em formato de um **artigo em PDF**. Além disso, deve ser feita uma análise com **duas funções limitantes (bounds) diferentes**, sendo uma dada pelo professor (Seção 3) e outra escolhida pelos alunos (que deve ser melhor que a dada). A função limitante dos alunos deve ser a **default** na implementação, e a dada pelo professor é escolhida usando a opção de linha de comando `-a`.

O texto deve conter:
- nome dos autores (alunos);
- introdução com o problema;
- a modelagem e sua explicação (de por que essa modelagem resolve o problema);
- detalhes da implementação (com exemplos de uso);
- análise do uso das funções limitantes.

Nesta análise devem ser feitas e comparadas contagens de **número de nós da árvore** e **tempo de execução** (com relatório gerado pelo programa). Outras métricas também podem ser usadas.

Todas as referências que forem usadas devem estar citadas corretamente no texto.

Para facilitar a análise, o programa deve ter a opção de fazer ou não os cortes por viabilidade e otimalidade:
- com a opção `-f` os cortes por **viabilidade** não devem estar ativos;
- com a opção `-o` os cortes por **otimalidade** são desligados.

Você pode usar bibliotecas para estruturas de dados (como listas, conjuntos etc.), mas **não** para o algoritmo de resolução principal do problema. O programa deve compilar e executar nas servidoras do DINF.

O trabalho deve ser entregue com um **makefile** de forma que ao digitar o comando `make` o executável `abey` seja construído.

### Resumo dos requisitos

**Texto:**
- Identificação
- Explicação do problema
- Modelagem
- Análise das funções limitantes
- Detalhes da implementação

**Implementação:**
- Executável de nome `abey`
- Default: todos os cortes (viabilidade e otimalidade) ativos, função limitante criada pelos autores
- `-f`: desliga cortes de viabilidade
- `-o`: desliga cortes de otimalidade
- `-a`: usa a função limitante dada pelo professor
- Gera relatório em `stderr` com número de nós da árvore e tempo gasto (excluindo tempo de E/S)

**Entrega:** arquivo compactado `.tar.gz` enviado por e-mail para `andre@inf.ufpr.br` (turma BCC1) ou `murilo@inf.ufpr.br` (turma BCC2), com assunto `"Otimização-trabalho 2"` (exatamente). O trabalho pode ser feito em equipes de até **3 alunos**.

---

## 2 O Problema — Leilão Virtual

No fim do século passado, em 1995, foi fundada uma empresa de leilão virtual que foi a precursora do comércio eletrônico. Vamos imaginar que temos a nossa própria empresa de leilão virtual, chamada **abey**. Mas nossa empresa tenta não contribuir com desigualdades, evitando que pessoas com grande poder aquisitivo comprem todos os produtos, mesmo que isso signifique menos lucro.

Em um evento de leilão temos **p** produtos à venda (uma unidade cada), com seus preços mínimos (maiores que zero). Temos também **c** clientes, cada um com uma oferta para cada produto. Podemos assumir que as ofertas sempre são maiores que os preços mínimos. Se a oferta de compra para um determinado produto é zero, entendemos que este cliente **não quer** este produto.

O objetivo é que **cada cliente compre no máximo um produto** e que o **ganho (bruto) com a venda seja máximo**.

### 2.1 Formato de Entrada e Saída

A entrada e a saída devem usar os fluxos padrão (`stdin` e `stdout`).

**Entrada:** dois números representando `p` e `c`, seguidos de `p` conjuntos de `c` números representando as ofertas. O primeiro conjunto são as ofertas de cada cliente (em ordem) para o produto 1, o segundo para o produto 2, e assim por diante.

```
p c
o1,1  o1,2  ...  o1,c
o2,1  o2,2  ...  o2,c
...
op,1  op,2  ...  op,c
```

**Saída:** lista com as ofertas aceitas, indicando os índices dos produtos e dos clientes — dois números por linha, separados por um espaço, onde o primeiro é o índice do produto e o segundo, do cliente. Ao final, em uma linha separada, o valor total arrecadado (ganho bruto).

### 2.2 Exemplos

> *Nota: o número de nós e o tempo gasto foram omitidos, pois podem variar com a modelagem e a função limitante escolhida.*

#### 2.2.1 Exemplo com p = 2, c = 2

**Entrada:**
```
2 2
1 2
2 1
```

**Saída:**
```
1 2
2 1
4
```

#### 2.2.2 Exemplo com p = 2, c = 3

**Entrada:**
```
2 3
10 1 2
20 2 1
```

**Saída:**
```
1 2
2 3
22
```

---

## 3 Função Limitante Dada

Dados os arremates já feitos, **A**, com pares `(i, j)` onde o produto `i` foi arrematado pelo cliente `j`, e os conjuntos de produtos ainda por serem arrematados, **P**, e clientes ainda sem comprar nada, **C**, define-se:

$$B_{\text{dada}}(A, P, C) = \sum_{(i,j) \in A} o_{i,j} \;+\; |P| \cdot \max\{o_{i,j} \mid i \in P,\; j \in C\}$$

Ou seja, **B_dada** é a soma dos valores dos arremates já feitos mais o valor da **oferta mais alta** para qualquer produto ainda não arrematado feita por qualquer cliente que ainda não comprou nada, multiplicado pelo **número de produtos restantes**.

---

## 4 Dicas

Para fazer o Branch & Bound é preciso escolher uma **estratégia de ramificação**. Esta estratégia deveria (embora não seja essencial) só passar por soluções (parciais) viáveis.

Lembre que uma função limitante em um problema de **maximização** deve ser sempre **maior ou igual** ao valor ótimo do subproblema, para garantir que nenhuma solução ótima seja cortada.
