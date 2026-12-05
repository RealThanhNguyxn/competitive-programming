# Choosing White Balls

[Original problem](https://www.hackerrank.com/challenges/choosing-white-balls)

- **Difficulty:** Hard

There are $n$ balls in a row, and each ball is either *black* (`B`) or *white* (`W`). Perform $k$ removal operations with the goal of *maximizing the number of white balls* picked. For each operation $i$ (where $1 \le i \le k$):

1. Choose an integer, $x_i$, uniformly and independently from $1$ to $n - i + 1$ (inclusive).
2. Remove the ${x_i}^{th}$ ball from either the left end or right end of the row, which decrements the number of available balls in the row by $1$. You can choose to remove the ball from whichever end in each step maximizing the expected total number of white balls picked at the end.

Given a string describing the initial row of balls as a sequence of $n$ `W`'s and `B`'s, find and print the [expected](https://en.wikipedia.org/wiki/Expected_value) number of *white* balls providing that you make all choices optimally. A correct answer has an *absolute* error of *at most* $10^{-6}$.

## Input Format

The first line contains two space-separated integers describing the respective values of $n$ (the number of balls) and $k$ (the number of operations).   
The second line describes the initial sequence balls as a single string of $n$ characters; each character is either `B` or `W` and describes a *black* or *white* ball, respectively.

## Constraints

* $1 \le k \le n < 30$

## Output Format

Print a single floating-point number denoting the expected number of *white* balls picked. Your answer is considered to be correct if it has an *absolute* error of *at most* $10^{-6}$.

## Sample Input 0

```
3 1
BWW
```

## Sample Output 0

```
1.0000000000
```

## Explanation 0

![image](images/5525aa7b8f25eabaaaa4d114d5c1366a579dfcdb9b40f5e01c799504b128aae6.png)

Independent of your choice of [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem), one *white* ball will always be picked so the expected number of *white* balls chosen after [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem) operation is [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem). Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem) as our answer.

## Sample Input 1

```
4 2
WBWB
```

## Sample Output 1

```
1.5000000000
```

## Explanation 1

We perform the following [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem) operations:

1. ![image](images/f2576b997afd44cf65dab3603f41a18c82cf73775f053e1f20bc0c10fb0e1dde.png)   
   Independent of your choice of [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem), a *white* ball will always be chosen during the first operation (meaning the expected number of *white* balls in the first operation is [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem)).
2. ![image](images/2bf1fcab302664a823cb7bd3220f70c291df04c2166f760efb2a8ce28f45f4d8.png)   
   For the second operation, there are [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem) possible row orderings (depending on which ball was picked during the first operation). In the first possible row ordering, the probability of picking a *white* ball is [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem). In the second possible row ordering, the probability of picking a *white* ball is [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem). This means the expected number of *white* balls chosen in the second operation is [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem).

After performing all [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem) operations, we print the total expected number of *white* balls chosen, which is [formula on the original problem](https://www.hackerrank.com/challenges/choosing-white-balls/problem).
