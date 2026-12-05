# Interval Selection

[Original problem](https://www.hackerrank.com/challenges/interval-selection)

- **Difficulty:** Medium

Given a set of $n$ intervals, find the size of its largest possible subset of intervals such that no three intervals in the subset share a common point.

## Input Format

The first line contains an integer, $s$, denoting the number of interval sets you must find answers for. The $s \cdot (n + 1)$ subsequent lines describe each of the $s$ interval sets as follows:

1. The first line contains an integer, $n$, denoting the number of intervals in the list.
2. Each line $i$ of the $n$ subsequent lines contains two space-separated integers describing the respective starting ($a_i$) and ending ($b_i$) boundaries of an interval.

## Constraints

* $1 \le s \le 100$
* $2 \le n \le 1000$
* $1 \le a_i \le b_i \le 10^9$

## Output Format

For each of the $s$ interval sets, print an integer denoting the size of the largest possible subset of intervals in the given set such that no three points in the subset overlap.

## Sample Input

```
4
3
1 2
2 3
2 4
3
1 5
1 5
1 5
4
1 10
1 3
4 6
7 10
4
1 10
1 3
3 6
7 10
```

## Sample Output

```
2
2
4
3
```

## Explanation

For set [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), all three intervals fall on point [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) so we can only choose any [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) of the intervals. Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) on a new line.

For set [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), all three intervals span the range from [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) so we can only choose any [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) of them. Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) on a new line.

For set [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), we can choose all [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) intervals without having more than two of them overlap at any given point. Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) on a new line.

For set [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), the intervals [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) all overlap at point [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), so we must only choose [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) of these intervals to combine with the last interval, [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem), for a total of [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) qualifying intervals. Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/interval-selection/problem) on a new line.
