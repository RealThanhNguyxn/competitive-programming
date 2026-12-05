# Breadth First Search: Shortest Reach

[Original problem](https://www.hackerrank.com/challenges/bfsshortreach)

- **Difficulty:** Medium

Consider an undirected graph where each edge weighs 6 units. Each of the nodes is labeled consecutively from 1 to n.

You will be given a number of queries. For each query, you will be given a list of edges describing an undirected graph. After you create a representation of the graph, you must determine and report the shortest distance to each of the other nodes from a given starting position using the *breadth-first search* algorithm ([BFS](https://en.wikipedia.org/wiki/Breadth-first_search)). Return an array of distances from the start node in node number order. If a node is unreachable, return $-1$ for that node.

**Example**   
The following graph is based on the listed inputs:

![image](images/41ddcc4d716e87d0c9533166cc098bb2793df7a8aada2bdfa3b7bbb39f54d869.png)

$n = 5$ // number of nodes   
$m = 3$ // number of edges   
$edges = [1,2],[1,3],[3,4]$   
$s = 1$ // starting node

All distances are from the start node $1$. Outputs are calculated for distances to nodes $2$ through $5$: $[6, 6, 12, -1]$. Each edge is $6$ units, and the unreachable node $5$ has the required return distance of $-1$.

**Function Description**

Complete the *bfs* function in the editor below. If a node is unreachable, its distance is $-1$.

bfs has the following parameter(s):

* *int n*: the number of nodes
* *int m*: the number of edges
* *int edges[m][2]*: start and end nodes for edges
* *int s*: the node to start traversals from

Returns   
*int[n-1]:* the distances to nodes in increasing node number order, not including the start node (-1 if a node is not reachable)

## Input Format

The first line contains an integer $q$, the number of queries.
Each of the following $q$ sets of lines has the following format:

* The first line contains two space-separated integers $n$ and $m$, the number of nodes and edges in the graph.
* Each line $i$ of the $m$ subsequent lines contains two space-separated integers, $u$ and $v$, that describe an edge between nodes $u$ and $v$.
* The last line contains a single integer, $s$, the node number to start from.

## Constraints

* $1 \le q \le 10$
* $2 \le n \le 1000$
* $1 \le m \le \frac{n \cdot (n - 1)}{2}$
* $1 \le u, v, s \le n$

## Sample Input

```
2
4 2
1 2
1 3
1
3 1
2 3
2
```

## Sample Output

```
6 6 -1
-1 6
```

## Explanation

We perform the following two queries:

1. The given graph can be represented as:   
   ![image](images/432db27a940996760beedbeda3965fbccc3206dc149a1bba491ae645fae3a3ca.png)   
   where our *start* node, [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), is node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem). The shortest distances from [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) to the other nodes are one edge to node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), one edge to node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), and an infinite distance to node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) (which it is not connected to). We then return an array of distances from node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) to nodes [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) (respectively): [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem).
2. The given graph can be represented as:   
   ![image](images/4dd27ec29a489a922d652b0c48696691daa55b2cca8c4275e8c4ba10ba28efff.png)   
   where our *start* node, [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), is node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem). There is only one edge here, so node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) is unreachable from node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) and node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) has one edge connecting it to node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem). We then return an array of distances from node [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) to nodes [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) (respectively): [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem).

**Note:** Recall that the actual length of each edge is [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem), and we return [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem) as the distance to any node that is unreachable from [formula on the original problem](https://www.hackerrank.com/challenges/bfsshortreach/problem).
