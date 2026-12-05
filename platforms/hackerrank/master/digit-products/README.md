# Digit Products

[Original problem](https://www.hackerrank.com/challenges/digit-products)

- **Difficulty:** Medium

Let $D(X)$ be a function that calculates the digit product of $X$ in base $10$ without leading zeros. For instance:

$D(0) = 0$   
$D(234) = 2 \times 3 \times 4 = 24$   
$D(104) = 1 \times 0 \times 4 = 0$

You are given three positive integers $A, B$ and $K$. Determine how many integers exist in the range $[A, B]$ whose digit product equals $K$. Formally speaking, you are required to count the number of distinct integer solutions of $X$ where $A \leqslant X \leqslant B$ and $D(X) = K$.

## Input Format

The first line contains $T$, the number of test cases.   
The next $T$ lines each contain three positive integers: $A$, $B$ and $K$, respectively.

**Constraints**   
$T \leqslant 10000$   
$1 \leqslant A \leqslant B \leqslant 10^{100}$   
$1 \leqslant K \leqslant 10^{18}$

## Output Format

For each test case, print the following line:

*Case* [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem)[formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) is the test case number, starting at [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem).   
[formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) is the number of integers in the interval [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) whose digit product is equal to [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem).

Because [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) can be a huge number, print it modulo [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem).

## Sample Input

```
2
1 9 3
7 37 6
```

## Sample Output

```
Case 1: 1
Case 2: 3
```

## Explanation

In the first test case, there is only one number [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) in the interval [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem).

In the second test case, there are three numbers [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) in the interval [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem) whose digit product equals [formula on the original problem](https://www.hackerrank.com/challenges/digit-products/problem).
