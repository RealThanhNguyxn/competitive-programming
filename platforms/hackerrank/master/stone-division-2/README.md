# Stone Division, Revisited

[Original problem](https://www.hackerrank.com/challenges/stone-division-2)

- **Difficulty:** Medium

You have a pile of $n$ stones that you want to split into multiple piles, as well as a set, $S$, of $m$ distinct integers. We define a *move* as follows:

* First, choose a pile of stones. Let's say that the chosen pile contains $y$ stones.
* Next, look for some $x \in S$ such that $x \ne y$ and $y$ is divisible by $x$ (i.e., $x$ is a factor of $y$); if such an $x$ exists, you can split the pile into $\frac{y}{x}$ equal smaller piles.

You are given $q$ queries where each query consists of $n$ and $S$. For each query, calculate the maximum possible number of moves you can perform and print it on a new line.

## Input Format

The first line contains an integer, $q$, denoting the number of queries. The $2 \cdot q$ subsequent lines describe each query in the following format:

1. The first line contains two space-separated integers describing the respective values of $n$ (the size of the initial pile in the query) and $m$ (the size of the set in the query).
2. The second line contains $m$ distinct space-separated integers describing the values in set $S$.

## Constraints

* $1\le q \le 10$
* $1 \le n \le 10^{12}$
* $1 \le m \le 1000$
* $1 \le s_i \le 10^{12}$

**Subtask**

* $1 \le m \le 10$ for $30\%$ of the maximum score.

## Output Format

For each query, calculate the maximum possible number of moves you can perform and print it on a new line.

## Sample Input 0

```
1
12 3
2 3 4
```

## Sample Output 0

```
4
```

## Explanation 0

Initially there is a pile with [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) stones:

![image](images/8b529b29972421ec5e3d8efa32391c6ff7c97d8d1388bf2b682d393225934ba3.png)

You can make a maximal [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) moves, described below:

* Select [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) from [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) and split it into [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) equal piles of size [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) to get:   
  ![image](images/9b8dff051b01a26d36adde47651f74a689b772fc855d81a14486d930ea1d76ea.png)
* Select [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) from [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) and split a pile of size [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) into [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) equal piles of size [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) to get:   
  ![image](images/c060e3c5f110c4324db84769959f7c1f7900a4a291a010205093aa06f18c0975.png)
* Repeat the previous move again on another pile of size [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) to get:   
  ![image](images/efc7717ccd334fa4091e6122df03c9189a4c16c5823cfd8be6ab9487519fe97a.png)
* Repeat the move again on the last pile of size [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) to get:   
  ![image](images/8700a7867a19d2b906ee4bc5511b27abd97cf8a39c2f4affc31df1905342a608.png)

As there are no more available moves, we print [formula on the original problem](https://www.hackerrank.com/challenges/stone-division-2/problem) (the number of moves) on a new line.
