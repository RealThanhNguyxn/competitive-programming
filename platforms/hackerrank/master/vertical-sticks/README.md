# Vertical Sticks

[Original problem](https://www.hackerrank.com/challenges/vertical-sticks)

- **Difficulty:** Medium

Given an array of integers $Y=[y_1, y_2, \ldots, y_n]$, we have $n$ line segments, such that, the endpoints of $i^{th}$ segment are $(i, 0)$ and $(i, y_i)$. Imagine that from the top of each segment a horizontal ray is shot to the left, and this ray stops when it touches another segment or it hits the y-axis. We construct an array of $n$ integers, $[v_1, v_2, \ldots, v_n]$, where $v_i$ is equal to length of ray shot from the top of segment $i$. We define $V(y_1, y_2, \ldots, y_n) = v_1 + v_2 + \ldots + v_n$.   
  
For example, if we have $Y=[3,2,5,3,3,4,1,2]$, then $v_1, v_2, \ldots, v_8 = [1,1,3,1,1,3,1,2]$, as shown in the picture below:

![](images/5ce2816a7baa7bece414e5a05df2c80dd300b625d055b02dbce1d4c9aef67b6c.png "vertical.png")

For each permutation $p$ of $[1, 2, \ldots, n]$, we can calculate $V(y_{p_1}, y_{p_2}, \ldots, y_{p_n})$. If we choose a uniformly random permutation $p$ of $[1, 2, \ldots, n]$, what is the expected value of $V(y_{p_1}, y_{p_2}, \ldots, y_{p_n})$?

## Input Format

The first line contains a single integer *T* (1 <=*T*<= 100). *T* test cases follow.   
The first line of each test-case is a single integer *N* (1 <= *n* <= 50), and the next line contains positive integer numbers $y_1, y_2 ..., y_n$ separated by a single space ($0 < y_i <= 1000$).

## Output Format

For each test-case output expected value of $V(y_{p_1}, y_{p_2}, \ldots, y_{p_n})$, rounded to two digits after the decimal point.

## Sample Input

```
6
3
1 2 3
3
3 3 3
3
2 2 3
4
10 2 4 4
5
10 10 10 5 10
6
1 2 3 4 5 6
```

## Sample Output

```
4.33
3.00
4.00
6.00
5.80
11.15
```

## Explanation

**Case 1:** We have [formula on the original problem](https://www.hackerrank.com/challenges/vertical-sticks/problem),   
[formula on the original problem](https://www.hackerrank.com/challenges/vertical-sticks/problem).   
Average of these values is 4.33.   
**Case 2:** No matter what the permutation is, [formula on the original problem](https://www.hackerrank.com/challenges/vertical-sticks/problem), so the answer is 3.00.   
**Case 3:** [formula on the original problem](https://www.hackerrank.com/challenges/vertical-sticks/problem),   
[formula on the original problem](https://www.hackerrank.com/challenges/vertical-sticks/problem),   
[formula on the original problem](https://www.hackerrank.com/challenges/vertical-sticks/problem),   
and average of these values is 4.00.
