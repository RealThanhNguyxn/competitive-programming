# Queen's Attack II

[Original problem](https://www.hackerrank.com/challenges/queens-attack-2)

- **Difficulty:** Medium

You will be given a square chess board with one queen and a number of obstacles placed on it. Determine how many squares the queen can attack.

A [queen](https://en.wikipedia.org/wiki/Queen_%28chess%29) is standing on an $n \times n$ [chessboard](https://en.wikipedia.org/wiki/Chess). The chess board's rows are numbered from $1$ to $n$, going from bottom to top. Its columns are numbered from $1$ to $n$, going from left to right. Each square is referenced by a tuple, $(r, c)$, describing the row, $r$, and column, $c$, where the square is located.

The queen is standing at position $(r_q, c_q)$. In a single move, she can attack any square in any of the eight directions (left, right, up, down, and the four diagonals). In the diagram below, the green circles denote all the cells the queen can attack from $(4, 4)$:

![image](images/73ceb98c5f4581b32b85b2e017a541c558c598a8e9f24d3e5577bb06a68dd156.png)

There are obstacles on the chessboard, each preventing the queen from attacking any square beyond it on that path. For example, an obstacle at location $(3, 5)$ in the diagram above prevents the queen from attacking cells $(3, 5)$, $(2, 6)$, and $(1, 7)$:

![image](images/8495e80f00d8bb965188a67ee83c9957ba61272415d39309809edce099e7d604.png)

Given the queen's position and the locations of all the obstacles, find and print the number of squares the queen can attack from her position at $(r_q, c_q)$. In the board above, there are $24$ such squares.

**Function Description**

Complete the *queensAttack* function in the editor below.

queensAttack has the following parameters:   
- *int n:* the number of rows and columns in the board   
- *nt k:* the number of obstacles on the board   
- *int r\_q:* the row number of the queen's position   
- *int c\_q:* the column number of the queen's position   
- *int obstacles[k][2]:* each element is an array of $2$ integers, the row and column of an obstacle

**Returns**   
- *int:* the number of squares the queen can attack

## Input Format

The first line contains two space-separated integers $n$ and $k$, the length of the board's sides and the number of obstacles.   
The next line contains two space-separated integers $r_q$ and $c_q$, the queen's row and column position.   
Each of the next $k$ lines contains two space-separated integers $r[i]$ and $c[i]$, the row and column position of $obstacle[i]$.

## Constraints

* $0 \lt n \leq 10^5$
* $0 \leq k \leq 10^5$
* A single cell may contain more than one obstacle.
* There will never be an obstacle at the position where the queen is located.

**Subtasks**

For $30\%$ of the maximum score:

* $0 \lt n \leq 100$
* $0 \leq k \leq 100$

For $55\%$ of the maximum score:

* $0 \lt n \leq 1000$
* $0 \leq k \leq 10^5$

## Sample Input 0

```
4 0
4 4
```

## Sample Output 0

```
9
```

## Explanation 0

The queen is standing at position [formula on the original problem](https://www.hackerrank.com/challenges/queens-attack-2/problem) on a [formula on the original problem](https://www.hackerrank.com/challenges/queens-attack-2/problem) chessboard with no obstacles:

![image](images/5f1b6f318db4fc14dc10ab496cad0b77dcccbd627ed7747565f1e09963817daa.png)

## Sample Input 1

```
5 3
4 3
5 5
4 2
2 3
```

## Sample Output 1

```
10
```

## Explanation 1

The queen is standing at position [formula on the original problem](https://www.hackerrank.com/challenges/queens-attack-2/problem) on a [formula on the original problem](https://www.hackerrank.com/challenges/queens-attack-2/problem) chessboard with [formula on the original problem](https://www.hackerrank.com/challenges/queens-attack-2/problem) obstacles:

![image](images/64a24fb66a41636d641e3f7bfaf58a2a3e3ce10e35de6f05b7aaf1fe2226d421.png)

The number of squares she can attack from that position is [formula on the original problem](https://www.hackerrank.com/challenges/queens-attack-2/problem).

## Sample Input 2

```
1 0
1 1
```

## Sample Output 2

```
0
```

## Explanation 2

Since there is only one square, and the queen is on it, the queen can move 0 squares.
