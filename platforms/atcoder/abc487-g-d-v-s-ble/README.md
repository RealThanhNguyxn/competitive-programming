# D///v///s///ble

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_g)

- **Limits:** Time Limit: 3 sec / Memory Limit: 1024 MiB

Score : $575$ points

### Problem Statement

Find the minimum length $|S|$ of a sequence of positive integers $S = (s_1, s_2, \dots, s_{|S|})$ that satisfies the following condition for every $i$ ($1 \leq i \leq N$).

* Among the integers $k$ ($1 \leq k \leq |S|$) such that $s_k = A_i$, at least $B_i$ are divisible by $A_i$.

### Constraints

* $1 \leq N \leq 18$
* $1 \leq A_1 < A_2 < \dots < A_N \leq 6 \times 10^5$
* $1 \leq B_i \leq 10^9$
* All input values are integers.

---

### Input

The input is given from Standard Input in the following format:

```
N
A_1 B_1
\vdots
A_N B_N
```

### Output

Print the answer.

---

### Sample Input 1

```
3
2 3
3 2
5 1
```

### Sample Output 1

```
8
```

For example, the sequence $S = (8, 2, 3, 2, 5, 3, 8, 2)$ of length $8$ satisfies the condition.

No sequence of length less than $8$ satisfies the condition, so the answer is $8$.

---

### Sample Input 2

```
8
1 135628914
4 47690215
7 46154392
243 641814
2450 157440
6480 60024
14406 26975
110250 264
```

### Sample Output 2

```
389380950
```
