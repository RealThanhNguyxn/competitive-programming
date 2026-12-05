# Melonpan

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_c)

- **Limits:** Time Limit: 2 sec / Memory Limit: 1024 MiB

Score : $300$ points

### Problem Statement

There is a square melon bread whose surface is divided into a grid with $N$ rows and $N$ columns.  
The hardness of the cell at the $i$-th row from the top and the $j$-th column from the left $(1\leq i,j\leq N)$ is $A_{i,j}$.

Takahashi starts eating the melon bread from the top-left cell and eats the cells one at a time.
Here, each cell he eats from the $2$-nd one onward must satisfy all of the following conditions.

* It is a cell not yet eaten that shares a side with the cell eaten just before it.
* An even-numbered cell he eats (the $2$-nd, $4$-th, $\ldots$) has (strictly) smaller hardness than the cell eaten just before it.
* An odd-numbered cell he eats (the $3$-rd, $5$-th, $\ldots$) has (strictly) greater hardness than the cell eaten just before it.

Find the minimum possible number of cells he eats until he eats the bottom-right cell (**including** the bottom-right cell itself).  
If it is impossible to eat the bottom-right cell while satisfying the conditions, print $-1$.

### Constraints

* $1 \leq N \leq 500$
* $1 \leq A_{i,j} \leq 10^6$
* All input values are integers.

---

### Input

The input is given from Standard Input in the following format:

```
N
A_{1,1} A_{1,2} \ldots A_{1,N}
A_{2,1} A_{2,2} \ldots A_{2,N}
\vdots
A_{N,1} A_{N,2} \ldots A_{N,N}
```

### Output

Print the minimum possible number of cells he eats until he eats the bottom-right cell. If it is impossible to eat the bottom-right cell while satisfying the conditions, print $-1$.

---

### Sample Input 1

```
3
7 5 1
6 5 1
8 3 3
```

### Sample Output 1

```
7
```

The hardness of the melon bread is as shown in the left figure below.  
By eating the melon bread in the order shown in the right figure below, he can eat the bottom-right cell as the $7$-th cell.  
This is the minimum number of cells eaten, so print $7$.
Here, (the heads of) the blue arrows indicate the even-numbered cells he eats, and (the heads of) the red arrows indicate the odd-numbered cells he eats.

![](images/ff630e014f4dabc9be2494d94827699252034faca70a27059f091c41c96bcb23.png)

---

### Sample Input 2

```
2
1 1
1 1
```

### Sample Output 2

```
-1
```

Note that he cannot eat a cell with the same hardness as the cell eaten just before it.
