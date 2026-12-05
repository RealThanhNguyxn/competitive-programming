# Magic Number Tree

[Original problem](https://www.hackerrank.com/challenges/james-tree)

- **Difficulty:** Medium

James has a tree with $n$ nodes $n-1$ edges where the $i^{th}$ edge has a length, $w_i$. He wants to play a game involving $n$ moves. During each move, he performs the following steps:

* Randomly chooses some node $x_i$ from the tree. Each node has an equal probability of being chosen.
* Calculates the distance from node $x_i$ to each node reachable from $x_i$ using one or more edges.
* Deletes node $x_i$.

For example, the diagram below shows what happens when we choose a random node and delete it from the tree:

![image](images/ab9b99e7d044c8e002064ee94f2357e50baceae0a7980dc64fe965ee8a88f252.png)

After $n$ moves, the tree is empty and the game ends.

James defines the magic number, $m$, as the sum of all numbers calculated in step $2$ of each move. Let $E_{m}$ be the [expected value](https://en.wikipedia.org/wiki/Expected_value) of $m$.

Give the tree's edges and their respective lengths, calculate and the print the value of $(E_{m} \times n!)\ \text{mod}\ (10^9+9)$. It is guaranteed that $E_{m} \times n!$ is an integer.

**Note**

Due to a bug in the system, you might see `accepted` verdict in this problem even if you don't pass all the test cases. Please ignore that verdict, only the score you get is important in the ranklist.

## Input Format

The first line contains an integer, $n$, denoting the number of nodes.   
Each of the $n-1$ subsequent lines contains three space-separated integers describing the respective values of $u_i$, $v_i$, and $w_i$, meaning that there is an edge of length $w_i$ connecting nodes $u_i$ and $v_i$.

## Constraints

* $1 \le n \le 5000$
* $1 \le u_i,v_i \le n$
* $1 \le w_i \le 10^9$

**Subtasks**

* For $30\%$ of the max score $n \le 10$
* For $60\%$ of the max score $n \le 400$

## Output Format

Print a single integer denoting the value of $(E_{m} \times n!)\ \text{mod}\ (10^9+9)$.

## Sample Input

```
3
2 1 2
3 2 3
```

## Sample Output

```
50
```

## Explanation

Let [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem) be the distance between node [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem) and node [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem). Here are the [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem) different variants:

1. [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem)

   ![image](images/0e73a85441f036cc17f89035f5ef3134142d91996f81432c857b0436147114ef.png)
2. [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem)

   ![image](images/1731d1896a46d7c68075c93a94604029c018a25eb5dda2fac60b9adc520241ac.png)
3. [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem). [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem). [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem). [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem)
6. [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem). [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem)

The expected value of the magic number is [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem). We then print the value of [formula on the original problem](https://www.hackerrank.com/challenges/james-tree/problem).
