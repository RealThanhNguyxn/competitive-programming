# Jenny's Subtrees

[Original problem](https://www.hackerrank.com/challenges/jenny-subtrees)

- **Difficulty:** Hard

Jenny loves experimenting with [trees](https://en.wikipedia.org/wiki/Tree_%28graph_theory%29). Her favorite tree has $n$ nodes connected by $n - 1$ edges, and each edge is $1$ unit in length. She wants to cut a *subtree* (i.e., a connected part of the original tree) of radius $r$ from this tree by performing the following two steps:

1. Choose a node, $x$, from the tree.
2. Cut a subtree consisting of *all* nodes which are *not further* than $r$ units from node $x$.

For example, the blue nodes in the diagram below depict a subtree centered at $x = 1$ that has radius $r = 2$:

![image](images/6e8a989b1cbab30f4abafd67f2a6acd066fc25bc0cb32415dee79d0c3d226013.png)

Given $n$, $r$, and the definition of Jenny's tree, find and print the number of *different* subtrees she can cut out. Two subtrees are considered to be different if they are not [isomorphic](https://en.wikipedia.org/wiki/Graph_isomorphism).

## Input Format

The first line contains two space-separated integers denoting the respective values of $n$ and $r$.   
Each of the next $n - 1$ subsequent lines contains two space-separated integers, $x$ and $y$, describing a bidirectional edge in Jenny's tree having length $1$.

## Constraints

* $1 \le n \le 3000$
* $0 \le r \le 3000$
* $1 \le x,y \le n$

**Subtasks**

For $50\%$ of the max score:

* $1 \le n \le 500$
* $0 \le r \le 500$

## Output Format

Print the total number of different possible subtrees.

## Sample Input 0

```
7 1
1 2
1 3
1 4
1 5
2 6
2 7
```

## Sample Output 0

```
3
```

## Explanation 0

In the diagram below, blue nodes denote the possible subtrees:

![image](images/68133cb09aa7ca7d3cebab07a17db0f6c584f7d45e6acae1bcf4dda726c6237a.png)

The last [formula on the original problem](https://www.hackerrank.com/challenges/jenny-subtrees/problem) subtrees are considered to be the same (i.e., they all consist of two nodes connected by one edge), so we print [formula on the original problem](https://www.hackerrank.com/challenges/jenny-subtrees/problem) as our answer.

## Sample Input 1

```
7 3
1 2
2 3
3 4
4 5
5 6
6 7
```

## Sample Output 1

```
4
```

## Explanation 1

In the diagram below, blue nodes denote the possible subtrees:

![image](images/10961c9d297676898880345aca5d3f9cf46411f10a7c7a1de1d1762863f96731.png)

Here, we have four possible different subtrees.
