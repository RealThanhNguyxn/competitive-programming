# The Matchstick Experiment

[Original problem](https://www.hackerrank.com/challenges/matchstick-experiment)

- **Difficulty:** Medium

In an [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) grid, [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) matchsticks are placed at the boundaries between cells. For example, if [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem), the [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) matchsticks are placed in the following way:

![image](images/bfce751e58d3c6572e32098b56cbf6afd6e53be02ff87f9faead47d023101e53.png)

**The Experiment**

1. For each of the [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) matchsticks, remove it with probability [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem).
2. We define a *connected component* to be a maximal set of cells not isolated from one another by matchsticks. We calculate our [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) as the number of connected components in the grid with [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) cells, divided by [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem).

For example, suppose our grid looks like this after performing the first step:

![image](images/251f16f71defb1d63e1ee6e1eaf2f0c183bde7c4640b6f01f12179623d8663a7.png)

To calculate our [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem), we need to first find the number of connected components having [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) cells. The diagram below counts all such components consisting of [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) connected cells:

![image](images/d2a4575a7e80695333a1655242936027f524c7b26a8d9f3ebc71e6dd4e98af7b.png)

As you can see, there are [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) connected components of size [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem). From this, we perform the following calculation:
[formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem)

---

You are given [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) queries where each query consists of [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem), [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem). For each query, find and print the *expected* value of [formula on the original problem](https://www.hackerrank.com/challenges/matchstick-experiment/problem) on a new line.

**Need Help?** Check out [this learning aid](http://www.cs.princeton.edu/courses/archive/fall06/cos341/handouts/variance-notes.pdf) explaining some important properties of *expected values*.

## Input Format

The first line contains an integer, $q$, denoting the number of queries.   
Each of the $q$ subsequent lines contains three space-separated integers describing the respective values of integer $n$, integer $m$, and real number $p$.

## Constraints

* $0 \le p \le 1$
* $1 \le q, n, m \le 10^5$
* $p$ is a real number scaled to two decimal places (e.g., $1.23$).

**Subtask**

* For $\text{40%}$ of the total score, $q, n, m \le 300$

## Output Format

For each query, print a single real number on a new line denoting the answer to the query. Any answer having an absolute error within $10^{-9}$ of the true answer is acceptable.

## Sample Input 0

```
2
2 2 0.50
2 3 0.75
```

## Sample Output 0

```
0.4375000000
0.0810546875000
```

## Explanation 0

We can verify our answer by performing several brute-force simulations of the experiment and then averaging the scores.
