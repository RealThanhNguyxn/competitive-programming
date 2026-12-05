# The Great XOR

[Original problem](https://www.hackerrank.com/challenges/the-great-xor)

- **Difficulty:** Medium

Given a long integer $x$, count the number of values of $a$ satisfying the following conditions:

* $a \oplus x > x$
* $0 < a < x$

where $a$ and $x$ are long integers and $\oplus$ is the [bitwise XOR](https://en.wikipedia.org/wiki/Bitwise_operation#XOR) operator.

You are given $q$ queries, and each query is in the form of a long integer denoting $x$. For each query, print the total number of values of $a$ satisfying the conditions above on a new line.

For example, you are given the value $x=5$. Condition $2$ requires that $a < x$. The following tests are run:

$1 \oplus 5 = 4$   
$2 \oplus 5 = 7$   
$3 \oplus 5 = 6$   
$4 \oplus 5 = 1$

We find that there are $2$ values meeting the first condition: $2$ and $3$.

**Function Description**

Complete the *theGreatXor* function in the editor below. It should return an integer that represents the number of values satisfying the constraints.

theGreatXor has the following parameter(s):

* *x*: an integer

## Input Format

The first line contains an integer $q$, the number of queries.   
Each of the next $q$ lines contains a long integer describing the value of $x$ for a query.

## Constraints

* $1 \le q \le 10^{5}$
* $1 \le x \le 10^{10}$

**Subtasks**

For $50\%$ of the maximum score:

* $1 \le q \le 10^{3}$
* $1 \le x \le 10^{4}$

## Output Format

For each query, print the number of values of $a$ satisfying the given conditions on a new line.

## Sample Input 0

```
2
2
10
```

## Sample Output 0

```
1
5
```

## Explanation 0

We perform the following [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) queries:

1. For [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) the only value of [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) satisfying [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem). This also satisfies our other condition, as [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem). Because we have one valid [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) and there are no more values to check, we print [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) on a new line.
2. For [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem), the following values of [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem) satisfy our conditions:

   [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
   [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
   [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
   [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
   [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)

   There are five valid values of [formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem).

## Sample Input 1

```
2
5
100
```

## Sample Output 1

```
2
27
```

## Explanation 1

In the first case:   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
In the second case, the first 10 values are:   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/the-great-xor/problem)
