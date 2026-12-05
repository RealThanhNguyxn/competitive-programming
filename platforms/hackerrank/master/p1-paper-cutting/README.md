# Cutting Paper Squares

[Original problem](https://www.hackerrank.com/challenges/p1-paper-cutting)

- **Difficulty:** Easy

Mary has an $n \times m$ piece of paper that she wants to cut into $1 \times 1$ pieces according to the following rules:

* She can only cut *one piece of paper at a time*, meaning she *cannot* fold the paper or layer already-cut pieces on top of one another.
* Each cut is a straight line from one side of the paper to the other side of the paper. For example, the diagram below depicts the three possible ways to cut a $3 \times 2$ piece of paper:   
  ![example-cutting-squares.png](images/2d4a6d0262efe0739aba5bf9de9e85813ebee2def677da1994401e50efd2895d.png)

Given $n$ and $m$, find and print the minimum number of cuts Mary must make to cut the paper into $n \cdot m$ squares that are $1 \times 1$ unit in size.

## Input Format

A single line of two space-separated integers denoting the respective values of $n$ and $m$.

## Constraints

* $1 \le n, m \le 10^{9}$

## Output Format

Print a long integer denoting the minimum number of cuts needed to cut the entire paper into $1 \times 1$ squares.

## Sample Input

```
3 1
```

## Sample Output

```
2
```

## Explanation

Mary first cuts the [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) piece of paper into a [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) piece and a [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) piece. She then cuts the [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) piece into two [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) pieces:

![cutting-paper-squares.png](images/ee63b07bf07028a1694be293142eb7324091bf1f1041a54d5e0c815d0bfd6f26.png)

Because it took her two cuts to get [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) pieces of size [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem), we print [formula on the original problem](https://www.hackerrank.com/challenges/p1-paper-cutting/problem) as our answer.
