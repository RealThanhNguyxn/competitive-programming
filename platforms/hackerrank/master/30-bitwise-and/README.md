# Day 29: Bitwise AND

[Original problem](https://www.hackerrank.com/challenges/30-bitwise-and)

- **Difficulty:** Medium

**Objective**   
Welcome to the last day! Today, we're discussing bitwise operations. Check out the [Tutorial](https://www.hackerrank.com/challenges/30-bitwise-and/tutorial) tab for learning materials and an instructional video!

**Task**   
Given set $S = \{1, 2, 3,\ldots, N\}$. Find two integers, $A$ and $B$ (where $A \lt B$), from set $S$ such that the value of $A \text{&} B$ is the maximum possible *and also less than a given integer, $K$*. In this case, $\text{&}$ represents the *bitwise AND* operator.

**Function Description**   
Complete the *bitwiseAnd* function in the editor below.

*bitwiseAnd* has the following paramter(s):   
- *int N:* the maximum integer to consider   
- *int K:* the limit of the result, inclusive

**Returns**   
- *int:* the maximum value of $A \& B$ within the limit.

## Input Format

The first line contains an integer, $T$, the number of test cases.   
Each of the $T$ subsequent lines defines a test case as $2$ space-separated integers, $N$ and $K$, respectively.

## Constraints

* $1 \le T \le 10^3$
* $2 \le N \le 10^3$
* $2 \le K \le N$

## Sample Input

```
STDIN   Function
-----   --------
3       T = 3
5 2     N = 5, K = 2
8 5     N = 8, K = 5
2 2     N = 2, K = 2
```

## Sample Output

```
1
4
0
```

## Explanation

[formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
[formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)

All possible values of [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem) are:

1. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
6. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
7. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
8. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
9. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)
10. [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem)

The maximum possible value of [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem) that is also [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem), so we print [formula on the original problem](https://www.hackerrank.com/challenges/30-bitwise-and/problem) on a new line.
