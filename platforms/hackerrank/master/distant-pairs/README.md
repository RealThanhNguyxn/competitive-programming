# Distant Pairs

[Original problem](https://www.hackerrank.com/challenges/distant-pairs)

- **Difficulty:** Expert

We take a line segment of length $c$ on a one-dimensional plane and bend it to create a circle with circumference $c$ that's indexed from $0$ to $c - 1$. For example, if $c = 4$:

![image](images/8648c05fc30f3f991447f6dbff7b8ac124dbc66750012a197711adbf5488f751.png)

We denote a *pair* of points, $a$ and $b$, as $\rho(a, b)$. We then plot $n$ pairs of points (meaning a total of $2 \cdot n$ individual points) at various indices along the circle's circumference. We define the distance $d(a, b)$ between points $a$ and $b$ in pair $\rho(a, b)$ as $min(|a-b|, c-|a-b|)$.

Next, let's consider two pairs: $\rho(a_i, b_i)$ and $\rho(a_j, b_j)$. We define distance $d(\rho(a_i, b_i), \rho(a_j, b_j))$ as the *minimum* of the six distances between any two points among points $a_i$, $b_i$, $a_j$, and $b_j$. In other words:

$$
d(\rho_i, \rho_j) = min(d(a_i, a_j), d(a_i, b_i), d(a_i, b_j), d(b_i, b_j), d(a_j, b_i), d(a_j, b_j))
$$

For example, consider the following diagram in which the relationship between points in pairs at non-overlapping indices is shown by a connecting line:

![image](images/8bcd99a84dc3691021af2213c2980687ce2ede109f1826f90ac98363ecb3b77e.png)

Given $n$ pairs of points and the value of $c$, find and print the *maximum* value of $d(\rho_i, \rho_j)$, where $i \ne j$, among all pairs of points.

## Input Format

The first line contains two space-separated integers describing the respective values of $n$ (the number of pairs of points) and $c$ (the circumference of the circle).   
Each line $i$ of the $n$ subsequent lines contains two space-separated integers describing the values of $a_i$ and $b_i$ (i.e., the locations of the points in pair $i$).

## Constraints

* $1 \le c \le 10^6$
* $2 \le n \le 10^5$
* $0 \le a, b \lt c$

## Output Format

Print a single integer denoting the maximum $d(\rho_i$, $\rho_j)$, where $i \ne j$.

## Sample Input 0

```
5 8
0 4
2 6
1 5
3 7
4 4
```

## Sample Output 0

```
2
```

## Explanation 0

In the diagram below, the relationship between points in pairs at non-overlapping indices is shown by a connecting line:

![image](images/c95b5e229fbba64aedb1a27b69d7a6098441c34168819eb4fec00f3dfba2ec6a.png)

As you can see, the maximum distance between any two pairs of points is [formula on the original problem](https://www.hackerrank.com/challenges/distant-pairs/problem), so we print [formula on the original problem](https://www.hackerrank.com/challenges/distant-pairs/problem) as our answer.

## Sample Input 1

```
2 1000
0 10
10 20
```

## Sample Output 1

```
0
```

## Explanation 1

In the diagram below, we have four individual points located at three indices:

![image](images/9e1a2524836dab2238d600c360e2e78cf30096b6a27e942febc475a66b01f6c9.png)

Because two of the points overlap, the minimum distance between the two pairs of points is [formula on the original problem](https://www.hackerrank.com/challenges/distant-pairs/problem). Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/distant-pairs/problem) as our answer.
