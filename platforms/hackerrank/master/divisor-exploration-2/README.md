# Divisor Exploration II

[Original problem](https://www.hackerrank.com/challenges/divisor-exploration-2)

- **Difficulty:** Hard

You are given $q$ queries where each query is in the form of two integers, $m$ and $a$, such that:

$$
n = \prod\limits_{i = 1}^{m} p_i^{a+i} \text{, where } p_i \text{ is the } i^{th} \text{ prime.}
$$

For each query, find the following value:

$$
result = \sum\limits_{x|n} \sigma_{1}(x)
$$

where $x|n$ denotes that each $x$ is a [divisor](https://en.wikipedia.org/wiki/Divisor) of $n$ and $\sigma_{1}(x)$ is the *sum of the divisors* of $x$. Then print the value of $result \bmod (10^9 + 7)$ on a new line.

## Input Format

The first line contains an integer, $q$, denoting the number of queries.   
Each line $i$ of the $q$ subsequent lines contains two space-separated integers describing the respective values of $m_i$ and $a_i$ for query $i$.

## Constraints

* $1 \le q \le 50$
* $1 \le m \le 10^5$
* $0 \le a \le 10^5$

## Output Format

For each query, print a single integer denoting the value of $result \bmod (10^9 + 7)$ on a new line.

## Sample Input 0

```
3
2 0
3 0
2 4
```

## Sample Output 0

```
72
13968
196320
```

## Explanation 0

For the first query, we are given [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem). Recall that the sequence of prime numbers is [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem). We use [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem) to calculate [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem).

The divisors of [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem) are [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem). We then use them to calculate the following:

[formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem)

Finally, we print the value of [formula on the original problem](https://www.hackerrank.com/challenges/divisor-exploration-2/problem) on a new line. We then follow the same process to answer the second and third queries.
