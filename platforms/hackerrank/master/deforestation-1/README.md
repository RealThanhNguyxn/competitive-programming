# Deforestation

[Original problem](https://www.hackerrank.com/challenges/deforestation-1)

- **Difficulty:** Medium

Alice and Bob are playing a game with a rooted tree. The tree has $N$ vertices and the first node, $1$, is always the root. Here are the basic rules:

1. They move in alternating turns, and both players always move optimally.
2. During each move, a player removes an edge from the tree, disconnecting one of its leaves or branches. The leaf or branch that was disconnected from the rooted tree is removed from the game.
3. The first player to be unable to make a move loses the game.
4. Alice always makes the first move.

For example, the diagram below shows a tree of size $n = 7$, where the root is node $1$:
![tree-initial.png](images/0ccba9af765c3ad658b19e479804592c1d247a31acd2d2cdbbf718da2167b9ed.png)

Now, if a player removes the edge between $1$ and $4$, then nodes $4$ and $7$ become disconnected from the root and are removed from the game:

![tree-removed.png](images/53636f0626b83b30bbdee361df7b08bfbec382b922855bf7cc2ce37fb1550c3e.png)

Given the structure of the tree, determine and print the winner of the game. If Alice wins, print $\texttt{Alice}$; otherwise print $\texttt{Bob}$.

## Input Format

The first line contains a single integer, $T$, denoting the number of test cases.   
For each test case, the first line contains an integer, $N$, denoting the number of nodes in the tree.   
Each of the $N-1$ subsequent lines contains $2$ space-separated integers, $u$ and $v$, defining an edge connecting nodes $u$ and $v$.

## Constraints

* $1 \leq T \leq 100$
* $1 \leq N \leq 500$
* $1 \leq u, v \leq N$

## Output Format

For each test case, print the name of the winner (i.e., $\texttt{Alice}$ or $\texttt{Bob}$) on a new line.

## Sample Input

```
1
5
1 2
3 1
3 4
4 5
```

## Sample Output

```
Alice
```

## Explanation

*Test Case 0:*

Alice removes the edge connecting node [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem) to node [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem), effectively *trimming* nodes [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem) from the tree. Now the only remaining edges are [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem). Because Bob can't remove both of them, Alice will make the last possible move. Because the last player to move wins, we print [formula on the original problem](https://www.hackerrank.com/challenges/deforestation-1/problem) on a new line.
