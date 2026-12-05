# Mutual Recurrences

[Original problem](https://www.hackerrank.com/challenges/mutual-recurrences)

- **Difficulty:** Medium

Since you know [how to compute large Fibonacci numbers quickly](https://www.hackerrank.com/contests/infinitum10/challenges/fibonacci-finding-easy) using *matrix exponentiation*, let's take things to the next level.

Let [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem), [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem), [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem), [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem), [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem), [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem), [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) be positive integers. We define two bi-infinite sequences
[formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem)
and
[formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem)
as follows:

[formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem)

and

[formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem)

Given [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) and the eight integers above, find [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem). Since these values can be very large, output them modulo [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem).

This link may help you get started: <http://fusharblog.com/solving-linear-recurrence-for-programming-contest/>

## Input Format

The first line of input contains $T$, the number of test cases.   
Each test case consists of a single line containing nine space separated integers: $a$, $b$, $c$, $d$, $e$, $f$, $g$, $h$ and $n$, respectively.

**Constraints**   
$1 \leq T \leq 100$   
$1 \leq a,b,c,d,e,f,g,h < 10$   
$1 \leq n \leq 10^{18}$

## Output Format

For each test case, output a single line containing two space separated integers, $x_n \bmod 10^9$ and $y_n \bmod 10^9$.

## Sample Input

```
3
1 2 3 1 1 2 3 1 10
1 2 3 2 2 1 1 4 10
1 2 3 4 5 6 7 8 90
```

## Sample Output

```
1910 1910
909323 11461521
108676813 414467031
```

## Explanation

In the second test case, the following is a table of values [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) for [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem):

[formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem)

Remember that [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem) if [formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem).

One can verify this table by using the definition above. For example:   
[formula on the original problem](https://www.hackerrank.com/challenges/mutual-recurrences/problem)
