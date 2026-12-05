# Hyperspace Travel

[Original problem](https://www.hackerrank.com/challenges/hyperspace-travel)

- **Difficulty:** Medium

A group of $n$ friends living in an $m$-dimensional hyperspace want to meet up at some central location. The hyperspace is in the form of an $m$-dimensional grid, and each person can only move along grid lines. For example, to go from $(0, 0) \rightarrow (1, 1)$ in a $2$-dimensional space, one possible route is $(0, 0) \rightarrow (0, 1) \rightarrow (1, 1)$ for a total distance traveled of $2$ units.

Given the coordinates, $(X[0, 1, \ldots, m - 1])$, for $n$ friends, find a point at which all $n$ friends can meet such that the total sum of the distances traveled by all $n$ friends is minimal. If there are multiple such points, choose the lexicographically smallest one. The point $P_1[0, 1, \ldots, m - 1]$ is lexicographically smaller than $P_2[0, 1, \ldots, m - 1]$ if there exists such $j \lt m$ that $\forall i \lt j\,P_1[i] = P_2[i]$ and $P_1[j]<P_2[j]$.

## Input Format

The first line contains two space-separated integers describing the respective values of $n$ and $m$.   
Each line $i$ of the $n$ subsequent lines contains $m$ space-separated integers describing the respective coordinates (i.e., $x_0, x_1, \ldots, x_{m - 1}$) for friend $i$.

## Constraints

* $1 \le n \le 10^4$
* $1 \le m \le 10^2$
* $-10^9 \le x_i \le 10^9$

## Output Format

Print $m$ space-separated integers describing the coordinates of the meeting point.

## Sample Input

```
3 2
1 1
2 2
3 3
```

## Sample Output

```
2 2
```

## Explanation

There are [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) friends (we'll call them [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem)) located at points [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem). The minimal solution is for friends [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) to meet at friend [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem)'s current location; this means [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) travels [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) units from [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) travels [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) units from [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) stays put at [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem). The total distance traveled by all friends is [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem), which is minimal. Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) space-separated integers describing the coordinate where the [formula on the original problem](https://www.hackerrank.com/challenges/hyperspace-travel/problem) friends meet: `2 2`.
