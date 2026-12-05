# Balanced Forest

[Original problem](https://www.hackerrank.com/challenges/balanced-forest)

- **Difficulty:** Hard

Greg has a tree of nodes containing integer data. He wants to insert a node with some non-zero integer value somewhere into the tree. His goal is to be able to cut two edges and have the values of each of the three new trees sum to the same amount. This is called a *balanced forest*. Being frugal, the data value he inserts should be minimal. Determine the minimal amount that a new node can have to allow creation of a balanced forest. If it's not possible to create a balanced forest, return -1.

For example, you are given node values $c = [15,12,8,14,13]$ and $edges = [[1,2],[1,3],[1,4],[4,5]]$. It is the following tree:

![image](images/e889e163f8b5e936fa6de557de5ec7f94a82e6049442878275efbb79c7e6cef7.png)

The blue node is root, the first number in a node is node number and the second is its value. Cuts can be made between nodes $1$ and $3$ and nodes $1$ and $4$ to have three trees with sums $27$, $27$ and $8$. Adding a new node $w$ of $c[w] = 19$ to the third tree completes the solution.

**Function Description**

Complete the *balancedForest* function in the editor below. It must return an integer representing the minimum value of $c[w]$ that can be added to allow creation of a balanced forest, or $-1$ if it is not possible.

balancedForest has the following parameter(s):

* *c*: an array of integers, the data values for each node
* *edges*: an array of 2 element arrays, the node pairs per edge

## Input Format

The first line contains a single integer, $q$, the number of queries.

Each of the following $q$ sets of lines is as follows:

* The first line contains an integer, $n$, the number of nodes in the tree.
* The second line contains $n$ space-separated integers describing the respective values of $c[1], c[2], \ldots, c[n]$, where each $c[i]$ denotes the value at node $i$.
* Each of the following $n-1$ lines contains two space-separated integers, $x[j]$ and $y[j]$, describing edge $j$ connecting nodes $x[j]$ and $y[j]$.

## Constraints

* $1 \leq q \leq 5$
* $1 \leq n \leq 5 \times 10^4$
* $1 \leq c[i] \leq 10^9$
* Each query forms a valid undirected tree.

**Subtasks**

For $\text{30%}$ of the maximum score:

* $1 \leq n \leq 100$
* $1 \leq c[i] \leq 100$

For $\text{50%}$ of the maximum score:

* $1 \leq n \leq 2000$
* $1 \leq c[i] \leq 10^9$

## Output Format

For each query, return the minimum value of the integer $c[w]$. If no such value exists, return $-1$ instead.

## Sample Input

```
2
5
1 2 2 1 1
1 2
1 3
3 5
1 4
3
1 3 5
1 3
1 2
```

## Sample Output

```
2
-1
```

## Explanation

We perform the following two queries:

1. The tree initially looks like this:

![image](images/3f8c90cce044d2a37354ba77daff582d1ed317c4798a0a016d4b21bbc4e7463d.png)   
Greg can add a new node [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem) with [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem) and create a new edge connecting nodes [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem). Then he cuts the edge connecting nodes [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem) and the edge connecting nodes [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem). We now have a three-tree balanced forest where each tree has a sum of [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem).

![image](images/8840c218079b1272828833d0b4e6b66ecc85a02fd10db89bf3de0f9ebc9c6350.png)

2. In the second query, it's impossible to add a node in such a way that we can split the tree into a three-tree balanced forest so we return [formula on the original problem](https://www.hackerrank.com/challenges/balanced-forest/problem).
