# Coprime Conundrum

[Original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes)

- **Difficulty:** Medium

Arthur defines a function, $f(k)$, to be the number of $(p, q)$ pairs such that:

* $1 \lt p \le q \le k$
* $p$ and $q$ are [coprime](https://en.wikipedia.org/wiki/Coprime_integers).
* $p \cdot q = k$

Given an integer, $n$, help Arthur find and print the result of:

$$
\sum_{k = 1}^{n} f(k)
$$

## Input Format

The first line contains a single integer denoting $n$.

## Constraints

* $1 \le n \le 10^9$

**Subtasks**

* $1 \le n \le 150$ for $\text{30%}$ of the maximum score.
* $1 \le n \le 10^6$ for $\text{60%}$ of the maximum score.

## Output Format

Print the result of $\sum_{k = 1}^{n} f(k)$ on a new line.

## Sample Input

```
12
```

## Sample Output

```
3
```

## Explanation

The value of [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem) for [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem) is:

* For [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), there is only [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem) valid pair, [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), so [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), there is only [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem) valid pair, [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), so [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem)
* For [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), there is only [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem) valid pair, [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), so [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem)
* For all other [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem), the function returns [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem).

Thus, our final sum is the result of [formula on the original problem](https://www.hackerrank.com/challenges/arthur-and-coprimes/problem).
