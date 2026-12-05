# Construct the Array

[Original problem](https://www.hackerrank.com/challenges/construct-the-array)

- **Difficulty:** Medium

Your goal is to find the number of ways to construct an array such that consecutive positions contain different values.

Specifically, we want to construct an array with $n$ elements such that each element between $1$ and $k$, inclusive. We also want the first and last elements of the array to be $1$ and $x$.

Given $n$, $k$ and $x$, find the number of ways to construct such an array. Since the answer may be large, only find it modulo $10^9 + 7$.

For example, for $n = 4$, $k = 3$, $x = 2$, there are $3$ ways, as shown here:

![image](images/bda653c9d035143193e47de3823b7ea93136473ee3d97e271ce3a465441893a5.png)

Complete the function `countArray` which takes input $n$, $k$ and $x$. Return the number of ways to construct the array such that consecutive elements are distinct.

## Constraints

* $3 \le n \le 10^5$
* $2 \le k \le 10^5$
* $1 \le x \le k$

**Subtasks**

* For $20\%$ of the maximum score, $n \le 10^3$ and $k \le 10^2$

## Sample Input

[formula on the original problem](https://www.hackerrank.com/challenges/construct-the-array/problem), [formula on the original problem](https://www.hackerrank.com/challenges/construct-the-array/problem), [formula on the original problem](https://www.hackerrank.com/challenges/construct-the-array/problem)

## Sample Output

[formula on the original problem](https://www.hackerrank.com/challenges/construct-the-array/problem)

## Explanation

Refer to the diagram in the challenge statement.
