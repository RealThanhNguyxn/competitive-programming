# Two stamps

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_d)

- **Limits:** Time Limit: 2 sec / Memory Limit: 1024 MiB

Score : $400$ points

### Problem Statement

There is an infinite two-dimensional grid, where each cell is represented by a pair of integers $(r,c)$.
Specifically, there is exactly one cell $(0,0)$, and cell $(r,c)$ denotes the cell $r$ rows below and $c$ columns to the right of cell $(0,0)$.  
Here, $r$ and $c$ may be negative: $r<0$ means that the cell is $-r$ rows above cell $(0,0)$, and $c<0$ means that it is $-c$ columns to the left.  
Initially, all cells are painted white.

You are also given sets $S=\{(S^r_1,S^c_1), (S^r_2,S^c_2), \ldots, (S^r_N,S^c_N)\}$ and $T=\{(T^r_1,T^c_1), (T^r_2,T^c_2), \ldots, (T^r_M,T^c_M)\}$, consisting of $N$ and $M$ pairs of integers, respectively.

Takahashi can perform the following operation at most twice.

> Choose a pair of integers $(k^r,k^c)$. For each $1\leq i\leq N$, paint cell $(S^r_i+k^r,S^c_i+k^c)$ black.

Takahashi's goal is to reach a state after the operations where cell $(T^r_i,T^c_i)$ is painted black for every $1\leq i\leq M$, and all other cells are painted white.  
Determine whether Takahashi can achieve his goal, and if so, print one way to perform the operations.  
It is not necessary to minimize the number of operations.

### Constraints

* $1 \leq N \leq 2\times 10^5$
* $1 \leq M \leq 2\times 10^5$
* $1 \leq S^r_i,S^c_i \leq 10^6$
* $1 \leq T^r_i,T^c_i \leq 10^6$
* The pairs $(S^r_i,S^c_i)$ are all distinct.
* The pairs $(T^r_i,T^c_i)$ are all distinct.
* All input values are integers.

---

### Input

The input is given from Standard Input in the following format:

```
N M
S^r_1 S^c_1
S^r_2 S^c_2
\vdots
S^r_N S^c_N
T^r_1 T^c_1
T^r_2 T^c_2
\vdots
T^r_M T^c_M
```

### Output

If it is impossible to achieve the goal, print $-1$.  
If it is possible, print the number of operations $X$ ($0\leq X\leq 2$) on the first line, followed by $X$ lines.  
The $(i+1)$-th line $(1\leq i\leq X)$ should contain the integers $k^r,k^c$ chosen in the $i$-th operation, separated by a space.

If there are multiple ways to achieve the goal, any of them will be accepted.

---

### Sample Input 1

```
3 5
2 1
1 2
2 3
1 3
2 2
3 1
2 4
3 3
```

### Sample Output 1

```
2
0 1
1 0
```

We have $S=\{(2,1),(1,2),(2,3)\}$ and $T=\{(1,3),(2,2),(3,1),(2,4),(3,3)\}$.  
The left figure below shows cells $(2,1),(1,2),(2,3)$, and the right figure below shows cells $(1,3),(2,2),(3,1),(2,4),(3,3)$.

![](images/bd274b2b25cecb4a34b183922ab00417660cdc75eb753165fc90b657c5115fd5.png)

First, performing the operation with $(k^r,k^c)=(0,1)$ paints the red cells in the left figure below.  
Next, performing the operation with $(k^r,k^c)=(1,0)$ paints the blue and purple cells in the right figure below. The purple cell is one that was already painted in the $1$-st operation.  
After the $2$ operations, only cells $(1,3),(2,2),(3,1),(2,4),(3,3)$ are painted black, so this is one output that satisfies the conditions.

![](images/aa4755495d534a562871cea95af827a78b1a9f0b746e5ffa442ad8a919260079.png)

---

### Sample Input 2

```
2 3
1 1
1 2
1 1
1 2
2 1
```

### Sample Output 2

```
-1
```

---

### Sample Input 3

```
5 9
1 1
1 2
1 3
1 4
2 1
1 1
1 2
1 3
1 4
1 5
1 6
2 1
2 2
2 3
```

### Sample Output 3

```
-1
```

It is impossible to paint the cells to satisfy the conditions with at most $2$ operations, so print $-1$.
