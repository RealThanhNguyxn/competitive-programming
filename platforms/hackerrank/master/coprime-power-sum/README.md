# Coprime Power Sum

[Original problem](https://www.hackerrank.com/challenges/coprime-power-sum)

- **Difficulty:** Advanced

Given two integers, $m$ and $k$, Alice loves to calculate their power sum using the following formula:

$$
PowerSum(m, k) \equiv \sum_{i=1}^{m} i^k
$$

Bob has a set, $s$, of $n$ distinct *pairwise coprime* integers. Bob hates multiples of these integers, so he subtracts $i^k$ from Alice's power sum for each $i$ $\in$ $[1,m]$ whenever there exists at least one $j \in [1,n]$ such that $i \bmod s_j \equiv 0$.

Alice and Bob are now confused about the final value of the power sum and decide to turn to Eve for help. Can you write a program that helps Eve solve this problem? Given $q$ queries consisting of $n$, $m$, and $k$, print the value of the power sum modulo $10^9 + 7$ on a new line for each query.

## Input Format

The first line contains an integer, $q$, denoting the number of queries. The $2 \cdot q$ lines describe each query over two lines:

1. The first line contains three space-separated integers denoting the respective values of $n$ (the number of integers in Bob's set), $k$ (the exponent variable in the power sum formula), and $m$ (the upper range bound in the power sum formula).
2. The second line contains $n$ distinct space-separated integers describing the respective elements in set $s$.

## Constraints

* $1 \leq q \leq 2$
* $1 \leq n \leq 50$
* $0 \leq k \leq 10$
* $1 \leq m \leq 10^{12}$
* $1 \leq s_j \leq 10^{12}$
* $s_i \ne s_j \text{, where } i \ne j$
* $gcd(s_i, s_j) \equiv 1 \text{, where } i \ne j$

## Output Format

For each query, print the resulting value of the power sum after Bob's subtraction, modulo $10^9 + 7$.

## Sample Input

```
2
2 1 10
2 3
3 2 18
4 13 9
```

## Sample Output

```
13
1055
```

## Explanation

We perform the following [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) queries:

1. Alice first calculates the sum [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem). Bob's set contains [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) only, so he subtracts the power of all numbers that are multiples of [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) and/or [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) from Alice's sum to get: [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem). We then print the result of [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) on a new line.
2. Alice first calculates the sum [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem). Bob then subtracts multiples of [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem), [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) from Alice's sum to get: [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem). We then print the result of [formula on the original problem](https://www.hackerrank.com/challenges/coprime-power-sum/problem) on a new line.
