# Red Knight's Shortest Path

[Original problem](https://www.hackerrank.com/challenges/red-knights-shortest-path)

- **Difficulty:** Medium

In ordinary chess, the pieces are only of two colors, black and white. In our version of chess, we are including new pieces with unique movements. One of the most powerful pieces in this version is the *red knight*.

The red knight can move to six different positions based on its current position (UpperLeft, UpperRight, Right, LowerRight, LowerLeft, Left) as shown in the figure below.

![image](images/acb2e9a0aea8f02ccdc66ab8c25ddc769e895df36e70eac16c9803f9d68bef6b.png)

The board is a grid of size $n \times n$. Each cell is identified with a pair of coordinates $(i,j)$, where $i$ is the row number and $j$ is the column number, both zero-indexed. Thus, $(0,0)$ is the upper-left corner and $(n-1, n-1)$ is the bottom-right corner.

Complete the function `printShortestPath`, which takes as input the grid size $n$, and the coordinates of the starting and ending position $(i_\mathit{start}, j_\mathit{start})$ and $(i_\mathit{end}, j_\mathit{end})$ respectively, as input. The function does not return anything.

Given the coordinates of the starting position of the red knight and the coordinates of the destination, print the minimum number of moves that the red knight has to make in order to reach the destination and after that, print the order of the moves that must be followed to reach the destination in the shortest way. If the destination cannot be reached, print only the word "Impossible".

*Note:* There may be multiple shortest paths leading to the destination. Hence, assume that the red knight considers its possible neighbor locations in the following order of priority: *UL, UR, R, LR, LL, L*. In other words, if there are multiple possible options, the red knight prioritizes the first move in this list, as long as the shortest path is still achievable. Check sample input $2$ for an illustration.

## Input Format

The first line of input contains a single integer $n$. The second line contains four space-separated integers $i_\mathit{start}, j_\mathit{start}, i_\mathit{end}, j_\mathit{end}$. $(i_\mathit{start}, j_\mathit{start})$ denotes the coordinates of the starting position and $(i_\mathit{end}, j_\mathit{end})$ denotes the coordinates of the final position.

## Constraints

* $5 \leq n \leq 200$
* $0 \leq i_\mathit{start}, j_\mathit{start}, i_\mathit{end}, j_\mathit{end} < n$
* the starting and the ending positions are different

## Output Format

If the destination can be reached, print two lines. In the first line, print a single integer denoting the minimum number of moves that the red knight has to make in order to reach the destination. In the second line, print the space-separated sequence of moves.

If the destination cannot be reached, print a single line containing only the word `Impossible`.

## Sample Input 0

```
7
6 6 0 1
```

## Sample Output 0

```
4
UL UL UL L
```

## Explanation 0

![image](images/21f4f4b8a3d1e855383fee2afbbab37d69f55ae9264210bdf77c52942b1e480d.png)

## Sample Input 1

```
6
5 1 0 5
```

## Sample Output 1

```
Impossible
```

## Explanation 1

![image](images/031fa3bc794b3497d4e2c4f1191955a88492afcc97aa105d339fdd73c23c55f3.png)

## Sample Input 2

```
7
0 3 4 3
```

## Sample Output 2

```
2
LR LL
```

## Explanation 2

![image](images/94b748db3f2cbf3b38394c86c10a2e0df3c87f7c8abdd4c94230d4cb4a8dfc6a.png)
