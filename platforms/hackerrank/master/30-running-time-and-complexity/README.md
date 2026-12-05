# Day 25: Running Time and Complexity

[Original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity)

- **Difficulty:** Medium

**Objective**   
Today we will learn about running time, also known as time complexity. Check out the [Tutorial](https://www.hackerrank.com/challenges/30-running-time-and-complexity/tutorial) tab for learning materials and an instructional video.

**Task**   
A *prime* is a natural number greater than $1$ that has no positive divisors other than $1$ and itself. Given a number, $n$, determine and print whether it is $\texttt{Prime}$ or $\texttt{Not prime}$.

**Note:** If possible, try to come up with a $O(\sqrt{n})$ primality algorithm, or see what sort of optimizations you come up with for an $O(n)$ algorithm. Be sure to check out the *Editorial* after submitting your code.

## Input Format

The first line contains an integer, $T$, the number of test cases.   
Each of the $T$ subsequent lines contains an integer, $n$, to be tested for primality.

## Constraints

* $1 \le T \le 30$
* $1 \le n \le 2 \times 10^{9}$

## Output Format

For each test case, print whether $n$ is $\texttt{Prime}$ or $\texttt{Not prime}$ on a new line.

## Sample Input

```
3
12
5
7
```

## Sample Output

```
Not prime
Prime
Prime
```

## Explanation

*Test Case 0:* [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem).   
[formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) is divisible by numbers other than [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) and itself (i.e.: [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem), [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem), [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem), [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem)), so we print [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) on a new line.

*Test Case 1:* [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem).   
[formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) is only divisible [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) and itself, so we print [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) on a new line.

*Test Case 2:* [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem).   
[formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) is only divisible [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) and itself, so we print [formula on the original problem](https://www.hackerrank.com/challenges/30-running-time-and-complexity/problem) on a new line.
