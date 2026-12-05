# Functional Palindromes

[Original problem](https://www.hackerrank.com/challenges/functional-palindromes)

- **Difficulty:** Advanced

Let's define a function, $f$, on a string, $p$, of length $l$ as follows:

$$
f(p) = (p_1 \cdot a^{l-1} + p_2 \cdot a^{l-2} + \dots + p_l \cdot a^0) \bmod m
$$

where $p_i$ denotes the [ASCII value](http://ascii.cl/) of the $i^{th}$ character in string $p$, $a=100001$, and $m=10^9+7$.

Nikita has a string, $s$, consisting of $n$ lowercase letters that she wants to perform $q$ queries on. Each query consists of an integer, $k$, and you have to find the value of $f(w_k)$ where $w_k$ is the $k^{th}$ [alphabetically smallest](https://en.wikipedia.org/wiki/Lexicographical_order) [palindromic](https://en.wikipedia.org/wiki/Palindrome) [substring](https://en.wikipedia.org/wiki/Substring) of $s$. If $w_k$ doesn't exist, print $-1$ instead.

## Input Format

The first line contains $2$ space-separated integers describing the respective values of $n$ (the length of string $s$) and $q$ (the number of queries).   
The second line contains a single string denoting $s$.   
Each of the $q$ subsequent lines contains a single integer denoting the value of $k$ for a query.

## Constraints

* $1 \le n, q \le 10^5$
* $1 \le k \le \frac{n \cdot (n + 1)}{2}$
* It is guaranteed that string $s$ consists of lowercase English alphabetic letters only (i.e., $\texttt{a}$ to $\texttt{z}$).
* $a = 10^5 + 1$
* $m = 10^9 + 7$.

**Scoring**

* $1 \le n, q \le 10^3$ for $\text{25%}$ of the test cases.
* $1 \le n, q \le 10^5$ for $\text{100%}$ of the test cases.

## Output Format

For each query, print the value of function $f(w_{k})$ where $w_{k}$ is the $k^{th}$ *alphabetically smallest palindromic substring* of $s$; if $w_{k}$ doesn't exist, print $-1$ instead.

## Sample Input

```
5 7
abcba
1
2
3
4
6
7
8
```

## Sample Output

```
97
97
696207567
98
29493435
99
-1
```

## Explanation

There are [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem) palindromic substrings of [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem). Let's list them in lexicographical order and find value of [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem):

1. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
6. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
7. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem), [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem)
8. [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem) doesn't exist, so we print [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem) for [formula on the original problem](https://www.hackerrank.com/challenges/functional-palindromes/problem).
