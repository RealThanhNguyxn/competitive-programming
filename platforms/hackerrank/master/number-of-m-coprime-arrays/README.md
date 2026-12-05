# Number of M-Coprime Arrays

[Original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays)

- **Difficulty:** Hard

An array of integers is called $m$-coprime if the following conditions are both satisfied:

* All the integers in the array are positive divisors of $m$.
* Each pair of adjacent elements in the array is [coprime](https://en.wikipedia.org/wiki/Coprime_integers) (i.e., element $i$ is always coprime with element $i + 1$).

Two arrays, $A$ and $B$, of size $n$ are *different* if and only if there exists an index $i$ such that $A[i] \ne B[i]$.

You are given $q$ queries where each query consists of integers $n$ and $m$. For each query, find the number of $m$-coprime arrays of size $n$, modulo $10^9 + 7$, and print it on a new line.

## Input Format

The first line contains an integer, $q$, denoting the number of queries.   
Each of the $q$ subsequent lines contains two space-separated integers describing the respective values of $n$ (the size of the array) and $m$.

## Constraints

* $1 \le q \le 100$
* $1 \le n, m \le 10^{18}$

## Output Format

For each query, print the number of $m$-coprime arrays of size $n$ modulo $10^9 + 7$ on a new line.

## Sample Input 0

```
1
2 6
```

## Sample Output 0

```
9
```

## Explanation 0

Given [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem), we want to find the possible [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)-coprime arrays of length [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem). The elements of each array must be taken from the set of divisors of [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem), which is [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem) for the given value of [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem). We then assemble all possible [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)-coprime arrays of size [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem):

1. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
6. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
7. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
8. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)
9. [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem)

As there are nine such arrays, we print the value of [formula on the original problem](https://www.hackerrank.com/challenges/number-of-m-coprime-arrays/problem) on a new line.
