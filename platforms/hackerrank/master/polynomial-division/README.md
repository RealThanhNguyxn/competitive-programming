# Polynomial Division

[Original problem](https://www.hackerrank.com/challenges/polynomial-division)

- **Difficulty:** Hard

Consider a sequence, $c_0, c_1, \dots c_{n-1}$, and a polynomial of degree $1$ defined as $Q(x) = a \cdot x + b$. You must perform $q$ queries on the sequence, where each query is one of the following two types:

* `1 i x`: Replace $c_i$ with $x$.
* `2 l r`: Consider the polynomial $P(x) = c_{l} \cdot x^0 + c_{l+1} \cdot x^1 + \dots + c_{r} \cdot x^{r-l}$ and determine whether $P(x)$ is divisible by $Q(x) = a \cdot x + b$ over the field $Z_p$, where $p = 10^9 + 7$. In other words, check if there exists a polynomial $R(x)$ with integer coefficients such that each coefficient of $P(x) - R(x) \cdot Q(x)$ is divisible by $p$. If a valid $R(x)$ exists, print `Yes` on a new line; otherwise, print `No`.

Given the values of $n$, $a$, $b$, and $q$ queries, perform each query in order.

## Input Format

The first line contains four space-separated integers describing the respective values of $n$ (the length of the sequence), $a$ (a coefficient in $Q(x)$), $b$ (a coefficient in $Q(x)$), and $q$ (the number of queries).   
The second line contains $n$ space-separated integers describing $c_0, c_1, \dots c_{n-1}$.   
Each of the $q$ subsequent lines contains three space-separated integers describing a query of either type `1` or type `2`.

## Constraints

* $1 \le n, q \le 10^5$
* For query type `1`: $0 \le i \le n - 1$ and $0 \le x < 10^9 + 7$.
* For query type `2`: $0 \le l \le r \le n - 1$.
* $0 \le a, b, c_i < 10^9 + 7$
* $a \ne 0$

## Output Format

For each query of type `2`, print `Yes` on a new line if $Q(x)$ is a divisor of $P(x)$; otherwise, print `No` instead.

## Sample Input 0

```
3 2 2 3
1 2 3
2 0 2
1 2 1
2 0 2
```

## Sample Output 0

```
No
Yes
```

## Explanation 0

Given [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem) and the initial sequence [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem), we perform the following [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem) queries:

1. [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem) is not a divisor of [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem), so we print `No` on a new line.
2. Set [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem), so [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem).
3. After the second query, [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem). Because [formula on the original problem](https://www.hackerrank.com/challenges/polynomial-division/problem), we print `Yes` on a new line.
