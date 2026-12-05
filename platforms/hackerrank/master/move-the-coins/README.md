# Move the Coins

[Original problem](https://www.hackerrank.com/challenges/move-the-coins)

- **Difficulty:** Hard

Alice and Bob are playing a game, defined below:

* There is an undirected tree graph with $n$ nodes that has the following properties:
  + Each node has $c_{i}$ golden coins.
  + Node $1$ is root of the tree.
  + The parent node of some node $u$ is defined as $p(u)$.
* Moves
  + Players move in turns.
  + During a move, a player can select a node $u>1$ and move one or more coins to $p(u)$.
  + If the current player can't make any move, they lose the game.

The game quickly becomes boring because the result is determined by the tree's configuration and the number of coins in each node (assuming that both players play optimally).

Alice decides to instead challenge Bob by asking him $q$ questions. For each question $i$:

1. Alice picks a node $u_i>1$ and *removes* the edge between $u_i$ and $p(u_i)$.
2. She picks another node $v$ and draws a new undirected edge between $u_i$ and $v_i$. So now $p(u_i)=v_i$.

Bob must determine if the first player has a winning strategy for the new tree or not. It's possible that after Alice draws the new edge, the graph will no longer be a tree; if that happens, the question is *invalid*. Each question is independent, so the answer depends on the initial state of the graph (and not on previous questions).

Given the tree and the number of coins in each node, can you help Bob answer all $q$ questions?

## Input Format

The first line contains an integer, $n$ (the number of nodes).   
The second line contains $n$ space-separated integers, $c_{1},c_{2}, \ldots, c_{n}$, describing the number of coins in each node.   
Each of the $n-1$ subsequent lines contains $2$ space-separated integers denoting an undirected edge between nodes $a$ and $b$, respectively.   
The next line contains an integer, $q$ (the number of questions Alice asks).   
Each of the $q$ subsequent lines contains $2$ space-separated integers, $u_{i}$ and $v_{i}$, respectively.

## Constraints

* $1 \le n,q \le 5 \times 10^4$
* $1 \le a,b \le n$
* $0 \le c_i \le 20$

For each question:

* $2 \le u_{i} \le n$
* $1 \le v_{i} \le n$
* $u_{i} \neq v_{i}$

## Output Format

On a new line for each question, print $\texttt{YES}$ if the first player has a winning strategy, print $\texttt{NO}$ if they do not, or print $\texttt{INVALID}$ if the question is not valid.

## Sample Input

```
6
0 2 2 1 3 2
1 2
1 3
3 4
3 5
4 6
3
6 2
4 1
3 6
```

## Sample Output

```
NO
YES
INVALID
```

## Explanation

Initally the tree looks like this:
![](images/cedd035e266650172401f0159d1b19d11f9c4e5cce734aa973cccf914ef9d08e.png "goldenagain.png")

After the first question ([formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem)), the tree looks like this:
![](images/1d545b8ce140685099f5d3216323ee58b7d1d3b4e55b1d897253df45e6d7721a.png "goldenagain(1).png")
Alice removes the edge conecting node [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) and makes [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) the new parent node of [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem). Because this configuration does not result in a winning strategy, we print [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) on a new line.

After the second question ([formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem)), the tree looks like this:
![](images/2c5ac2a36f9c2fbdbad1d73fb855dcceb7aa4884115ec795827e52db339f3bf2.png "goldenagain(5).png")
Alice removes the edge conecting node [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) and makes [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) the new parent node of [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem). Because this configuration results in a winning strategy, we print [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) on a new line.

After the third question ([formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem)), the graph is no longer a tree:
![](images/8c751c2044becb95ae70eb094bd06bd0c24bdd79540d0d54836a0f305023ae6e.png "goldenagain(6).png")
Alice removes the edge conecting node [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) and makes [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) the new parent node of [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem). The graph is now partitioned into two separate subgraphs (one of which is also not a tree); because the game must be played on a single undirected tree graph, we print [formula on the original problem](https://www.hackerrank.com/challenges/move-the-coins/problem) on a new line.
