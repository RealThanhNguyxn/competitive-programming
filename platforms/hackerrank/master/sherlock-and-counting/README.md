# Sherlock and Counting

[Original problem](https://www.hackerrank.com/challenges/sherlock-and-counting)

- **Difficulty:** Easy

Watson gives Sherlock two integers, $n$ and $k$, and asks him to count the number of positive integer $i$'s such that:   


$$
i \cdot (n-i) \le n \cdot k, \text{ and } i < n
$$

Given $q$ queries where each query consists of some $n$ and $k$, print the number of possible $i$'s for each query on a new line.

## Input Format

The first line contains an integer, $q$, denoting the number of times Watson queries Sherlock.   
Each of the $q$ subsequent lines contains two space-separated integers denoting the respective values of $n$ and $k$ for a query.

## Constraints

* $1 \le q \le 10^5$
* $1 \le n, k \le 10^9$

## Output Format

For each query, print the number of $i$'s satisfying the given formula on a new line.

## Sample Input

```
2
5 1
5 2
```

## Sample Output

```
2
4
```

## Explanation

Sherlock performs the following [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) queries:

1. The possible values of [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) satisfying Watson's formula for [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) are [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem). Because there are two such values, we print [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) on a new line.
2. The possible values of [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) satisfying Watson's formula for [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) are [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem), [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem), [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem). Because there are four such values, we print [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-counting/problem) on a new line.
