# Unique Colors

[Original problem](https://www.hackerrank.com/challenges/unique-colors)

- **Difficulty:** Advanced

You are given an unrooted tree of $n$ nodes numbered from $1$ to $n$. Each node $i$ has a color, $c_{i}$.

Let $d(i, j)$ be the number of different colors in the path between node $i$ and node $j$. For each node $i$, calculate the value of $sum_i$, defined as follows:

$$
sum_i= \sum_{j=1}^n d( i, j )
$$

Your task is to print the value of $sum_i$ for each node $1 \le i \le n$.

## Input Format

The first line contains a single integer, $n$, denoting the number of nodes.   
The second line contains $n$ space-separated integers, $c_1, c_2, \ldots, c_n$, where each $c_i$ describes the color of node $i$.   
Each of the $n-1$ subsequent lines contains $2$ space-separated integers, $a$ and $b$, defining an undirected edge between nodes $a$ and $b$.

## Constraints

* $1 \leq n \leq  10^5$
* $1 \leq c_{i} \leq 10^5$

## Output Format

Print $n$ lines, where the $i^{th}$ line contains a single integer denoting $sum_{i}$.

## Sample Input

```
5
1 2 3 2 3
1 2
2 3
2 4
1 5
```

## Sample Output

```
10
9
11
9
12
```

## Explanation

The *Sample Input* defines the following tree:
![](images/5d889ba64789a8702d0c5febc5768c1cc5e393dc2c0e0f4bf090ed8d1ca9f2bc.png "may(1).png")

Each [formula on the original problem](https://www.hackerrank.com/challenges/unique-colors/problem) is calculated as follows:

1. [formula on the original problem](https://www.hackerrank.com/challenges/unique-colors/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/unique-colors/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/unique-colors/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/unique-colors/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/unique-colors/problem)
