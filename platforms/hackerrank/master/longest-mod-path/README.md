# Longest Mod Path

[Original problem](https://www.hackerrank.com/challenges/longest-mod-path)

- **Difficulty:** Hard

In the middle of a nightmare, [Maxine](http://life-is-strange.wikia.com/wiki/Maxine_Caulfield) suddenly finds herself in a mysterious room with the following items:

1. A piece of paper with the word *score* and the integer $0$ written on it.
2. A map of the castle where the room is located.
   * There are $N$ rooms uniquely labeled from $1$ to $N$.
   * There are $N$ bidirectional corridors connecting pairs of rooms. The value of *score* changes every time she travels up or down a corridor, and this value differs depending on her direction of travel along the corridor. Each corridor can be traveled any number of times in either direction.
   * Every room is reachable from every other room.
   * Maxine is located in the room labeled $S$.
   * The exit is located in the room labeled $E$. Once this room is reached, *score* is reduced *modulo* $M$ and Maxine can (but is not required to) exit that level!

Assume some corridor $i$ (where $1 \le i \le N$) is associated with an integer, $x_i$, and connects rooms $a_i$ and $b_i$. Then:

* Traveling corridor $i$ from room $a_i$ to room $b_i$ *increases score* by $x_i$.
* Traveling corridor $i$ from room $b_i$ to room $a_i$ *decreases score* by $x_i$.

There are $Q$ levels to Maxine's nightmare castle, and each one has a different set of values for $S$, $E$, and $M$. Given the above information, help Maxine by finding and printing her maximum possible score for each level. Only you can help her wake up from this nightmare!

**Note:** Recall that the result of a modulo operation is *always non-negative*. For example, $(-8) \bmod 5 = 2$.

## Input Format

The first line contains a single integer, $N$, denoting the number of rooms.   
Each of the $N$ subsequent lines describes a corridor in the form of three space-separated integers denoting the respective values for $a_i$, $b_i$, and $x_i$.   
The next line contains a single integer, $Q$, denoting the number of queries.   
Each of the $Q$ subsequent lines describes a level in the form of three space-separated integers denoting its respective $S$, $E$, and $M$ values.

## Constraints

* $1 \le N \le 10^5$
* $1 \le a_i, b_i \le N$, $a_i \ne b_i$
* $1 \le x_i \le 10^9$
* $1 \le Q \le 10^5$

For each level:

* The room layout is the same
* $1 \le S, E \le N$
* $1 \le M \le 10^9$

**Subtask**

* $1 \le N, Q, M \le 300$ for $30\%$ of max score.

## Output Format

For each of the $Q$ levels, print the maximum possible score for that level on a new line.

## Sample Input

```
3
1 3 5
2 3 8
2 1 31
1
1 2 13
```

## Sample Output

```
12
```

## Explanation

The *Sample Input* represents the following setup:

![](images/57b8e1a1f7d8a66fc50851887cdf8f69ffea2a7b9d99efaa8601bd2b7cf546cb.png "longest-mod-path-sample.png")

We want to travel from room [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) to room [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) while maximizing the value of *score*. There are at least two ways to achieve the maximum *score* value of [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem):

1. Travel through corridors [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) times: [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem)

   [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem).
2. Travel through corridors [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) times: [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem)   
   [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem), because [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) is the smallest non-negative integer [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) such that [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem) divides [formula on the original problem](https://www.hackerrank.com/challenges/longest-mod-path/problem).
