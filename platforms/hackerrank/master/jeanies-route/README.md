# Jeanie's Route

[Original problem](https://www.hackerrank.com/challenges/jeanies-route)

- **Difficulty:** Medium

Byteland has $N$ cities (numbered from $1$ to $N$) and $N-1$ bidirectional roads. It is guaranteed that there is a route from any city to any other city.

Jeanie is a postal worker who must deliver $K$ letters to various cities in Byteland. She can start and end her delivery route in any city. Given the destination cities for $K$ letters and the definition of each road in Byteland, find and print the minimum distance Jeanie must travel to deliver all $K$ letters.

**Note:** The letters can be delivered in any order.

## Input Format

The first line contains two space-separated integers, $N$ (the number of cities) and $K$ (the number of letters), respectively.   
The second line contains $K$ space-separated integers describing the delivery city for each letter.   
Each line $i$ of the $N-1$ subsequent lines contains $3$ space-separated integers describing a road as $u_{i} \ v_{i} \ d_{i}$, where $d_i$ is the distance (length) of the bidirectional road between cities $u_i$ and $v_i$.

## Constraints

* $2 \le K \le N \le 10^5$
* $1 \le d_{i}\le 10^3$
* $\textit{Byteland is a weighted undirected acyclic graph.}$

## Output Format

Print the minimum distance Jeanie must travel to deliver all $K$ letters.

## Sample Input 0

```
5 3
1 3 4
1 2 1
2 3 2
2 4 2
3 5 3
```

## Sample Output 0

```
6
```

## Explanation 0

Jeanie has [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem) letters she must deliver to cities [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem), [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem) in the following map of Byteland:
![](images/c39a2e24bd9d786f8a8f458ea6e19070429a5400d69082fa4abfb649a33c5543.png "jub1.png")

One of Jeanie's optimal routes is [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem), for a total distanced traveled of [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem). Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/jeanies-route/problem) on a new line.
