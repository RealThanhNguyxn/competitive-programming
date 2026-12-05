# Uninchet

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_f)

- **Limits:** Time Limit: 2 sec / Memory Limit: 1024 MiB

Score : $525$ points

### Problem Statement

There is a tree with $N$ vertices, numbered $1,2,\ldots,N$.  
The $i$-th edge $(1\leq i\leq N-1)$ connects vertices $U_i$ and $V_i$.

Initially, all edges are painted white, and Takahashi can perform the following operation any number of times.

1. Choose an integer $v$ between $1$ and $N$, inclusive, and pay a cost of $C_v$.
2. Choose at most $K$ edges connecting vertex $v$ and another vertex, and paint them black.

Find the minimum total cost he needs to pay to paint all edges of the tree black.

### Constraints

* $1 \leq K < N \leq 2\times 10^5$
* $1\leq U_i < V_i\leq N$
* $1 \leq C_v \leq 10^9$
* All input values are integers.
* The given graph is a tree.

---

### Input

The input is given from Standard Input in the following format:

```
N K
U_1 V_1
U_2 V_2
\vdots
U_{N-1} V_{N-1}
C_1 C_2 \ldots C_N
```

### Output

Print the minimum total cost he needs to pay to paint all edges of the tree black.

---

### Sample Input 1

```
5 2
1 2
1 3
1 4
2 5
1 10 2 3 5
```

### Sample Output 1

```
7
```

The given tree is as follows.

![](images/67b20110a5f4edc626416a663a6c9d17b04b63d56376cbbd2919b4580e8b1fda.png)

Consider Takahashi performing operations in the following order. In one operation, he can choose at most $2$ edges.

* First, choose $v=1$. Pay a cost of $C_1=1$, and paint black the edge connecting vertices $1$ and $2$ and the edge connecting vertices $1$ and $3$. The tree becomes as shown on the left of the figure below.
* Next, choose $v=1$ again. Pay a cost of $C_1=1$, and paint black the edge connecting vertices $1$ and $4$. The tree becomes as shown in the center of the figure below.
* Finally, choose $v=5$. Pay a cost of $C_5=5$, and paint black the edge connecting vertices $5$ and $2$. The tree becomes as shown on the right of the figure below.

![](images/5b2d9d0b5c090d147aecd6f4b90a702284aea544b841e41f1b432d6367f64430.png)

In this way, he can paint all edges black by paying a total cost of $7$.  
This is the minimum, so print $7$.

---

### Sample Input 2

```
3 1
1 2
2 3
1000000000 1000000000 1000000000
```

### Sample Output 2

```
2000000000
```
