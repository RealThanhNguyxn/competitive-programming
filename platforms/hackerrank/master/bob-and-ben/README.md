# Bob and Ben

[Original problem](https://www.hackerrank.com/challenges/bob-and-ben)

- **Difficulty:** Medium

Bob and Ben are playing a game with forests! The game's rules are as follows:

* The game starts with a [forest](http://mathworld.wolfram.com/Forest.html) of $n$ trees.
* Bob always moves first and they take alternating turns. The first player with no available move loses the game.
* During each move, the player removes one node. If the node is *not a leaf*, then the whole tree vanishes; otherwise, the rest of the tree remains in the forest. We define a leaf to be a node with exactly $1$ connected edge.
* Both players play optimally, meaning they will not make a move that causes them to lose the game if some better, winning move exists.

We define each tree $i$ in the $n$-tree forest as follows:

* Tree $i$ is defined by two integers, $m_{i}$ (the number of nodes in the tree) and $k_{i}$ (a constant).
* Its nodes are numbered sequentially from $1$ to $m_{i}$.
* Its edges are numbered sequentially from $1$ to $m_{i} - 1$, and each edge $j$ connects node $j+1$ to node $\lfloor max (1, \frac{j}{k_i} )\rfloor$.

Given the values of $m_i$ and $k_i$ for each tree in the forest, can you determine who will win the game?

## Input Format

The first line contains an integer, $g$, denoting the number of games. The subsequent lines describe each game in the following format:

1. The first line contains an integer, $n$, denoting the number of trees in the forest.
2. Each of the $n$ subsequent lines contains two space-separated integers describing the respective values of $m_i$ and $k_i$ for tree $i$.

## Constraints

* $1 \le g \le 100$
* $1 \le n \le 10^6$
* $1 \le m_i \le 10^9$
* $2 \le k_i \le 100$
* The sum of $n$ over all games is at most $10^6$.

**Subtasks**

For $\text{50%}$ of the maximum score:

* The sum of $n$ over all games is at most $10^3$.
* $1 \le m_i \le 10^3$

For $\text{25%}$ of the maximum score:

* $1 \le  n, m_i, g \le 10$

## Output Format

For each game, print the name of the winner on a new line (i.e., `BOB` or `BEN`).

## Sample Input

```
2
2
1 2
1 3
1
3 2
```

## Sample Output

```
BEN
BOB
```

## Explanation

Bob and Ben play the following two games:

1. The forest consists of [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) trees containing one node each, and each tree has no edges as [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) are both [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) (so both trees have [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) edges). The sequence of moves is as follows:   
   ![image](images/11d4b26c2b744c2db5c0863ea03202eb0f14e97cb76768a9909995cebe68da9d.png)   
   We then print the name of the winner, `BEN`, on a new line.
2. The forest consists of [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) tree containing three nodes. We find the [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) edges like so:

   * Edge [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) connects node [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) to node [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem).
   * Edge [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) connects node [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem) to node [formula on the original problem](https://www.hackerrank.com/challenges/bob-and-ben/problem).

   The game then plays out as follows:   
   ![image](images/a917a4ef12486355f35d7c5404db4e8257424d78173f2a360ae2551f1496e65e.png)   
   We then print the name of the winner, `BOB`, on a new line.
