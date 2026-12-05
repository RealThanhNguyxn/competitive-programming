# Dijkstra: Shortest Reach 2

[Original problem](https://www.hackerrank.com/challenges/dijkstrashortreach)

- **Difficulty:** Hard

Given an undirected graph and a starting node, determine the lengths of the shortest paths from the starting node to all other nodes in the graph. If a node is unreachable, its distance is -1. Nodes will be numbered consecutively from $1$ to $n$, and edges will have varying distances or lengths.

For example, consider the following graph of 5 nodes:

```
Begin	End	Weight
1	2	5
2	3	6
3	4	2
1	3	15
```

![image](images/4179548bba8793d23d20640b1156aae0978bafa20eb7ac4f27042b25151e256f.png)   
Starting at node $1$, the shortest path to $2$ is direct and distance $5$. Going from $1$ to $3$, there are two paths: $1\rightarrow2\rightarrow3$ at a distance of $5+6=11$ or $1\rightarrow3$ at a distance of $15$. Choose the shortest path, $11$. From $1$ to $4$, choose the shortest path through $3$ and extend it: $1\rightarrow2\rightarrow3\rightarrow4$ for a distance of $11+2=13$ There is no route to node $5$, so the distance is $-1$.

The distances to all nodes in increasing node order, omitting the starting node, are `5 11 13 -1`.

**Function Description**

Complete the *shortestReach* function in the editor below. It should return an array of integers that represent the shortest distance to each node from the start node in ascending order of node number.

shortestReach has the following parameter(s):

* *n*: the number of nodes in the graph
* *edges*: a 2D array of integers where each $edges[i]$ consists of three integers that represent the start and end nodes of an edge, followed by its length
* *s*: the start node number

## Input Format

The first line contains $t$, the number of test cases.

Each test case is as follows:   
- The first line contains two space-separated integers $n$ and $m$, the number of nodes and edges in the graph.   
- Each of the next $m$ lines contains three space-separated integers $x$, $y$, and $r$, the beginning and ending nodes of an edge, and the length of the edge.   
- The last line of each test case has an integer $s$, denoting the starting position.

## Constraints

$1 \le t \le 10$   
$2 \le n \le 3000$   
$1 \le m \le \frac{N\times(N-1)}{2}$   
$1 \le x,y,s \le N$   
$1 \le r \le 10^5$

**If there are edges between the same pair of nodes with different weights, they are to be considered as is, like multiple edges.**

## Output Format

For each of the $t$ test cases, print a single line consisting $n-1$ space separated integers denoting the shortest distance to the $n-1$ nodes from starting position $s$ in increasing order of their labels, excluding $s$.

For unreachable nodes, print $-1$.

## Sample Input

```
1
4 4
1 2 24
1 4 20
3 1 3
4 3 12
1
```

## Sample Output

```
24 3 15
```

## Explanation

The graph given in the test case is shown as :

![image](images/7b20057bc6052e5d1a4adcdc4ca4f54df17e4266ce6f33ce29f87f31dfd1060c.png)   
\* The lines are weighted edges where weight denotes the length of the edge.

The shortest paths followed for the three nodes 2, 3 and 4 are as follows :

**1/S->2** - Shortest Path Value : [formula on the original problem](https://www.hackerrank.com/challenges/dijkstrashortreach/problem)

**1/S->3** - Shortest Path Value : [formula on the original problem](https://www.hackerrank.com/challenges/dijkstrashortreach/problem)

**1/S->3->4** - Shortest Path Value : [formula on the original problem](https://www.hackerrank.com/challenges/dijkstrashortreach/problem)
