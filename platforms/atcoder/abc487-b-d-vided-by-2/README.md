# D/vided by 2

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_b)

- **Limits:** Time Limit: 2 sec / Memory Limit: 1024 MiB

Score : $200$ points

### Problem Statement

You have decided to give Takahashi some slices of bread to eat.

Takahashi eats the slices one at a time.
When Takahashi eats a slice, its satisfaction is determined as follows.

* The satisfaction of the $1$-st slice is $A$.
* The satisfaction of each of the $2$-nd and subsequent slices is exactly half the satisfaction of the previous slice.

Determine whether it is possible to make the total satisfaction of the slices at least $B$. If it is possible, print the minimum number of slices required; otherwise, print $-1$.

### Constraints

* $1 \leq A,B \leq 100$
* All input values are integers.

---

### Input

The input is given from Standard Input in the following format:

```
A B
```

### Output

Print the answer.

---

### Sample Input 1

```
15 26
```

### Sample Output 1

```
3
```

When he eats $3$ slices, the satisfaction of each slice is as follows.

* The satisfaction of the $1$-st slice is $15$.
* The satisfaction of the $2$-nd slice is $7.5$.
* The satisfaction of the $3$-rd slice is $3.75$.

The total satisfaction of the $3$ slices is $15 + 7.5 + 3.75 = 26.25$.

---

### Sample Input 2

```
4 87
```

### Sample Output 2

```
-1
```
