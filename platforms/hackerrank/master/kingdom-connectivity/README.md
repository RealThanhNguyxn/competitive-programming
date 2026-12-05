# Kingdom Connectivity

[Original problem](https://www.hackerrank.com/challenges/kingdom-connectivity)

- **Difficulty:** Hard

It has been a prosperous year for King Charles and he is rapidly expanding his empire. In fact, he recently invaded his neighboring country and set up a new kingdom! This kingdom has many cities connected by **one-way roads.** To ensure higher connectivity, two cities are sometimes directly linked by more than one road.

In the new kingdom, King Charles has made one of the cities his financial capital and another city his warfare capital. He wants a better connectivity between these two capitals. The connectivity of a pair of cities, $a$ and $b$, is defined as the number of different paths from city $a$ to city $b$. A path may use a road more than once if possible. Two paths are considered different if they do not use the same sequence of roads the same number of times.

There are $n$ cities numbered $1$ to $n$ in the new kingdom and $m$ **one-way roads**. City $1$ is the financial capital and city $n$ is the warfare capital. Determine the number of different paths between cities $1$ and $n$. Since the number may be large, print the result modulo $10^9$ or $1000000000$.

**Note:** Two roads may connect the same cities, but they are still considered distinct for path connections.

For example, there are $n = 5$ cities connected by $m = 6$ roads as shown in the following graph:

![image](images/8b23b1f17cc43db19c9917c05b0365e8410d2bd43094acb5034428085a74a40c.png)

There are two direct paths and one cyclic path. Direct paths are $1 \rightarrow 2 \rightarrow 4 \rightarrow 5$ and $1 \rightarrow 2 \rightarrow 3$ and $1 \rightarrow 2 \rightarrow 4 \rightarrow 5$. The cycle $3 \leftrightarrow 4$ can be repeated any number of times, so there are infinite paths. If the connection $4 \rightarrow 3$ did not exist, there would be only the two direct paths.

**Function Description**

Complete the *countPaths* function in the editor below. It should print your result, modulo $10^9$ if there are limited paths or `INFINITE PATHS` if they are unlimited. There is no expected return value.

countPaths has the following parameters:   
- *n*: the integer number of cities   
- *edges*: a 2D integer array where $edges[i][0]$ is the source city and $edges[i][1]$ is the destination city for the directed road $i$

## Input Format

The first line contains two integers $n$ and $m$.   
Each of the following $m$ lines contains two space-separated integers that represent source and destination cities for a directed connection.

## Constraints

* $2 \le n \le 10^4$
* $1 \le m \le 10^5$
* $1 \le edges[i][0], edges[i][1] \le n$

## Output Format

Print the number of different paths from city $1$ to city $n$ modulo $10^9$. If there are infinitely many different paths, print `INFINITE PATHS`.

## Sample Input

**Sample Input 0**

```
5 5  
1 2  
2 4  
2 3  
3 4  
4 5
```

**Sample Output 0**

```
2
```

**Explanation 0**

![image](images/40de372f2d201380284b30d975c78ae7dfa7d022d15d06839d83c70d18bcf64f.png)

There are two possible paths from city [formula on the original problem](https://www.hackerrank.com/challenges/kingdom-connectivity/problem) to city [formula on the original problem](https://www.hackerrank.com/challenges/kingdom-connectivity/problem):   
[formula on the original problem](https://www.hackerrank.com/challenges/kingdom-connectivity/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/kingdom-connectivity/problem)

**Sample Input 1**

```
5 5  
1 2  
4 2  
2 3  
3 4  
4 5
```

**Sample Output 1**

```
INFINITE PATHS
```

**Explanation 1**

![image](images/fc3b2bef74c6f95970371b92a5127d36e8333d963a824c1eb4a699d4cd58bccd.png)

The cycle in the graph can be traversed an infinite number of times on the way to city [formula on the original problem](https://www.hackerrank.com/challenges/kingdom-connectivity/problem).
