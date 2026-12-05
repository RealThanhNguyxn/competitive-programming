# Clique

[Original problem](https://www.hackerrank.com/challenges/clique)

- **Difficulty:** Medium

A clique in a graph is set of nodes such that there is an edge between any two distinct nodes in the set. Finding the largest clique in a graph is a computationally difficult problem. Currently no polynomial time algorithm is known for solving this. However, you wonder what is the minimum size of the largest clique in any graph with $n$ nodes and $m$ edges.

For example, consider a graph with $n=4$ nodes and $m=5$ edges. The graph below shows $4$ nodes with $4$ edges and no cliques. It is evident that the addition of any $5^{th}$ edge must create two cliques with $3$ members each.

![image](images/67d6ad13811fce2a998bb6eec8de46cad40a7f32066208f83af88d97249e1ad4.png)

## Input Format

The first line contains an integer $t$, the number of test cases.

Each of the next $t$ lines contains two space-separated integers $n$ and $m$.

## Constraints

* $1 \le t \le 100000$
* $2 \le n \le 10000$
* $1 \le m \le \frac{n \times (n-1)}{2}$

## Output Format

For each test case, print the minimum size of the largest clique that must be formed given $n$ and $m$.

## Sample Input

```
3  
3 2  
4 6  
5 7
```

## Sample Output

```
2  
4  
3
```

## Explanation

For the first case, we have two cliques with two nodes each:

![image](images/e1719756d701e00862490b69bad71a84a393721d401f2946b2919c1e28de9343.png)

For the second test case, the only valid graph having [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem) nodes and [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem) edges is one where each pair of nodes is connected. So the size of the largest clique cannot be smaller than [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem).

![image](images/b3d77ee810be6777f309bfdab1b8c1ae3ebbc8593266febfea7edd31af72fe00.png)

For the third test case, it is easy to verify that any graph with [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem) nodes and [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem). The [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem) solid lines in the graph below indicate the maximum edges that can be added without forming a clique larger than [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem). The dashed lines could connect any two nodes not connected by solid lines producing a clique of size [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem).

![image](images/385418d6a3f04551849c1af04e315fbcb966ed14b7c37272e6c50c2dc595aae6.png)   
**Hints**
Turan's theorem gives us an upper bound on the number of edges a graph can have if we wish that it should not have a clique of size [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem). Though the bound is not exact, it is easy to extend the statement of the theorem to get an exact bound in terms of [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem). Once this is done, we can binary search for the largest [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem) such that [formula on the original problem](https://www.hackerrank.com/challenges/clique/problem). See: [Turan's Theorem](http://mathworld.wolfram.com/TuransTheorem.html)
