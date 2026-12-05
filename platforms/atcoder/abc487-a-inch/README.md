# Inch

[Original problem](https://atcoder.jp/contests/abc487/tasks/abc487_a)

- **Limits:** Time Limit: 2 sec / Memory Limit: 1024 MiB

Score : $100$ points

### Problem Statement

$1$ inch is exactly $2.54$ cm.

American Takahashi's height is $A$ inches, and Brazilian Takahashi's height is $B$ cm.

Print the result of comparing their heights in the following format.

* If American Takahashi is taller, print `A`.
* If Brazilian Takahashi is taller, print `B`.

It is guaranteed that the two have different heights.

### Constraints

* $1 \leq A \leq 100$
* $1 \leq B \leq 300$
* All input values are integers.
* $A$ inches and $B$ cm are different.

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
40 123
```

### Sample Output 1

```
B
```

$40$ inches is $101.6$ cm, which is less than $123$ cm.

---

### Sample Input 2

```
67 167
```

### Sample Output 2

```
A
```

$67$ inches is $170.18$ cm, which is greater than $167$ cm.
