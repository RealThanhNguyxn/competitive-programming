# Lazy White Falcon

[Original problem](https://www.hackerrank.com/challenges/lazy-white-falcon)

- **Difficulty:** Hard

White Falcon just solved the data structure problem below using heavy-light decomposition. Can you help her find a new solution that doesn't require implementing any fancy techniques?

There are $2$ types of query operations that can be performed on a tree:

1. `1 u x`: Assign $x$ as the value of node $u$.
2. `2 u v`: Print the sum of the node values in the unique path from node $u$ to node $v$.

Given a tree with $N$ nodes where each node's value is initially $0$, execute $Q$ queries.

## Input Format

The first line contains $2$ space-separated integers, $N$ and $Q$, respectively.   
The $N - 1$ subsequent lines each contain $2$ space-separated integers describing an undirected edge in the tree.   
Each of the $Q$ subsequent lines contains a query you must execute.

## Constraints

* $1 \leq N,Q \leq 10^5$
* $1 \leq x \leq 1000$
* It is guaranteed that the input describes a connected tree with $N$ nodes.
* Nodes are enumerated with $0$-based indexing.

## Output Format

For each type-$2$ query, print its integer result on a new line.

## Sample Input

```
3 3
0 1
1 2
1 0 1
1 1 2
2 0 2
```

## Sample Output

```
3
```

## Explanation

![](https://s3.amazonaws.com/hr-challenge-images/15812/1458794192-0cf036b4e2-LazyWhiteFalconExpl.png "Lazy White Falcon Expl.png")

After the first [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem) queries, the value of node [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem) and the value of node [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem). The third query requires us to print the sum of the node values in the path from nodes [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem), which is [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem). Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/lazy-white-falcon/problem) on a new line.
