# Matrix Land

[Original problem](https://www.hackerrank.com/challenges/matrix-land)

- **Difficulty:** Hard

You are playing a matrix-based game with the following setup and rules:

* You are given a matrix $A$ with $n$ rows and $m$ columns. Each cell contains some points. When a player passes a cell their score increases by the number written in that cell and the number in the cell becomes $0$. (If the cell number is positive their score increases, otherwise it decreases.)
* The player starts from any cell in the *first* row and can move *left*, *right* or *down*.
* The game is over when the player reaches the *last* row and stops moving.

![image](images/45e7e4c5e18a92d9f2517299f636dad0f01d6449628d73d97782be8f2450b1f0.png)

Print the maximum score that the player can get.

## Input Format

The first line contains $n$ and $m$. The next $n$ lines contain $m$ numbers each, $j^{th}$ number in $i^{th}$ line denotes the number that is written on cell $A_{i,j}$.

## Constraints

* $1 \le n \times m \le 4 \times 10^6$
* $-250 \le A_{i,j} \le 250$

**Subtasks**

* for $20\%$ tests $1 \le n,m \le 40$.
* for $20\%$ tests $40 < n,m \le 500$.

## Output Format

Print the maximum score that the player can get.

## Sample Input 0

```
4 5
1 2 3 -1 -2
-5 -8 -1 2 -150
1 2 3 -250 100
1 1 1 1 20
```

## Sample Output 0

```
37
```

## Explanation 0

Refer the image given in statement, the path followed is [formula on the original problem](https://www.hackerrank.com/challenges/matrix-land/problem) summing upto [formula on the original problem](https://www.hackerrank.com/challenges/matrix-land/problem).   
Note that, [formula on the original problem](https://www.hackerrank.com/challenges/matrix-land/problem) is traversed [formula on the original problem](https://www.hackerrank.com/challenges/matrix-land/problem) times, but the second time it only contributes [formula on the original problem](https://www.hackerrank.com/challenges/matrix-land/problem) to the sum.
