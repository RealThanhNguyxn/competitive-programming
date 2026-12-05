# Tile Painting: Revisited!

[Original problem](https://www.hackerrank.com/challenges/tile-painting-revisited)

- **Difficulty:** Hard

Nikita has a row of $N$ white tiles indexed from $1$ to $N$. This time, she's painting them green!

Find the number of ways Nikita can paint certain tiles in green so that the indices of the green tiles form an [Arithmetic Progression](https://en.wikipedia.org/wiki/Arithmetic_progression). As this value can be quite large, your answer must be modulo $(10^9 + 7)$.

**Note:** Nikita must paint *at least* $1$ tile.

## Input Format

The first line contains a single integer, $T$, denoting the number of test cases.   
Each test case consists of a single line containing an integer, $N$, denoting the length of row of tiles.

## Constraints

* $1 \le T \le 10$
* $1 \le N \le 10^{10}$

**Scoring**

* $1 \le N \le 2000$ for $20\%$ of test data.
* $1 \le N \le 10^5$ for $50\%$ of test data.
* $1 \le N \le 10^{10}$ for $100\%$ of test data.

## Output Format

On a new line for each test case, print the number of ways Nikita can paint her white tiles green so that the indices of the green tiles form an [Arithmetic Progression](https://en.wikipedia.org/wiki/Arithmetic_progression). Because this number can be quite large, your answer must be modulo $(10^9+7)$.

## Sample Input

```
3
3
4
5
```

## Sample Output

```
7
13
22
```

## Explanation

*Test Case 0:*

There are [formula on the original problem](https://www.hackerrank.com/challenges/tile-painting-revisited/problem) valid ways to paint the tiles:
![](images/53aeb63ed8de0329648576a7fc628e8aefa030eaa4a82bf4445b0520a36c303d.png "sub(1).png")

Thus, we print the result of [formula on the original problem](https://www.hackerrank.com/challenges/tile-painting-revisited/problem) on a new line, which is [formula on the original problem](https://www.hackerrank.com/challenges/tile-painting-revisited/problem).

*Test Case 1:*

There are [formula on the original problem](https://www.hackerrank.com/challenges/tile-painting-revisited/problem) valid ways to paint the tiles:

![](images/85aac53d610c208e177cee8325a90916625a5a40549418e10b63f0a0ca432330.png "sub(3).png")

Thus, we print the result of [formula on the original problem](https://www.hackerrank.com/challenges/tile-painting-revisited/problem) on a new line, which is [formula on the original problem](https://www.hackerrank.com/challenges/tile-painting-revisited/problem).
