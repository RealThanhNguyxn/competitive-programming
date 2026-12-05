# D//v//sible

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_e)

- **Limits:** Time Limit: 2 sec / Memory Limit: 1024 MiB

Score : $450$ points

### Problem Statement

Determine whether there are at least $K$ positive integers $n$ that satisfy all of the following conditions. If there are, print the $K$-th smallest of them, modulo $998244353$; otherwise, print $-1$.

* No digit other than `9` appears in the decimal representation of $n$.
* $n$ is divisible by $A$ but not divisible by $B$.

### Constraints

* $2 \leq A,B \leq 10^6$
* $1 \leq K \leq 10^{12}$
* All input values are integers.

---

### Input

The input is given from Standard Input in the following format:

```
A B K
```

### Output

Print the answer.

---

### Sample Input 1

```
11 37 3
```

### Sample Output 1

```
99999999
```

The $3$ smallest positive integers that satisfy all the conditions are $99,\ 9999,\ 99999999$.

---

### Sample Input 2

```
487 237169 1
```

### Sample Output 2

```
-1
```

There is no positive integer that satisfies all the conditions.

---

### Sample Input 3

```
488701 752601 1000000000000
```

### Sample Output 3

```
301003277
```

---

### Sample Input 4

```
1296 271441 7
```

### Sample Output 4

```
-1
```
