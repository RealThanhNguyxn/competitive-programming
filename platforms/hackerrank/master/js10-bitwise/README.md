# Day 6: Bitwise Operators

[Original problem](https://www.hackerrank.com/challenges/js10-bitwise)

- **Difficulty:** Easy

**Objective**

Today, we're practicing *bitwise operations*. Check the attached tutorial for more details.

**Task**

We define $S$ to be a sequence of distinct sequential integers from $1$ to $n$; in other words, $S = \{1, 2, 3,\ldots, n\}$. We want to know the maximum bitwise AND value of any two integers, $a$ and $b$ (where $a \lt b$), in sequence $S$ that is also *less than a given integer*, $k$.

Complete the function in the editor so that given $n$ and $k$, it returns the maximum $a \text{ & } b \lt k$.

**Note:** The $\text{&}$ symbol represents the [bitwise AND](https://en.wikipedia.org/wiki/Bitwise_operation#AND) operator.

## Input Format

The first line contains an integer, $q$, denoting the number of function calls.   
Each of the $q$ subsequent lines defines a dataset for a function call in the form of two space-separated integers describing the respective values of $n$ and $k$.

## Constraints

* $1 \le q \le 10^3$
* $2 \le n \le 10^3$
* $2 \le k \le n$

## Output Format

Return the maximum possible value of $a \text{ & } b \lt k$ for any $a \lt b$ in sequence $S$.

## Sample Input 0

```
3
5 2
8 5
2 2
```

## Sample Output 0

```
1
4
0
```

## Explanation 0

We perform the following [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) function calls:

1. When [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem), we have the following possible [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) values in set [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem):

   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | --- | --- | --- |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |
   | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) | [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) |

   The maximum of any [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) that is also [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem), so we return [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem).
2. When [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem), the maximum of any [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) in set [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) (see table above), so we return [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem).
3. When [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem), the maximum of any [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) in set [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) (see table above), so we return [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem).

## Sample Input 1

```
2
9 2
8 3
```

## Sample Output 1

```
1
2
```

## Explanation 1

We perform the following [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) function calls:

1. When [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem), the maximum of any [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) in set [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) (see table above), so we return [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem).
2. When [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem), the maximum of any [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) in set [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem) (see table above), so we return [formula on the original problem](https://www.hackerrank.com/challenges/js10-bitwise/problem).
