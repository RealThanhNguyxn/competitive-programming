# Manipulative Numbers

[Original problem](https://www.hackerrank.com/challenges/manipulative-numbers)

- **Difficulty:** Hard

Suppose that $A$ is a list of $n$ numbers $\{A_1, A_2, A_3, \ldots , A_n\}$ and $B = \{B_1, B_2, B_3, .. ,B_n\}$ is a permutation of these numbers, we say B is *K-Manipulative* if and only if:

$M(B) = minimum(B_1 \oplus B_2, B_2 \oplus B_3, B_3 \oplus B_4, \ldots , B_{n-1} \oplus B_n, B_n \oplus B_1 )$ is not less than $2^K$, where $\oplus$ represents the *XOR* operator.

You are given $A$. Find the largest $K$ such that there exists a *K-manipulative* permutation $B$.

**Input:**

The first line is an integer $N$. The second line contains $N$ space separated integers - $A_1\ A_2\ \ldots\ A_n$.

**Output:**   
The largest possible $K$, or $-1$ if there is no solution.

**Constraints:**

* $1 < n <= 100$
* $0 \le A_i \le 10^9, where\ i \in [1, n]$

## Sample Input 0

```
3
13 3 10
```

## Sample Output 0

```
2
```

## Explanation 0

Here the list [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). One possible permutation [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). Here [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem).   
So there exists a permutation [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) of [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) such that [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is not less than [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). However there does not exist any permutation [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) of [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) such that [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is not less than [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). So the maximum possible value of [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem).

## Sample Input 1

```
4
1 2 3 4
```

## Sample Output 1

```
1
```

## Explanation 1

Here the list [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). One possible permutation [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). Here [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem).   
So there exists a permutation [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) of [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) such that [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is not less than [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). However there does not exist any permutation [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) of [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) such that [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is not less than [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem). So the maximum possible value of [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/manipulative-numbers/problem).
