# Wet Shark and Two Subsequences

[Original problem](https://www.hackerrank.com/challenges/wet-shark-and-two-subsequences)

- **Difficulty:** Medium

One day, Wet Shark was given an array $X = \{x_1, x_2, \ldots, x_m\}$. As always, he started playing with its [subsequences](http://en.wikipedia.org/wiki/Subsequence).   
  
When you came to know about this habit, you presented him a task of finding all pairs of subsequences, $(A, B)$, which satisfies all of the following constraints. We will represent a pair of subsequence as $A = \{x_{a_1}, x_{a_2}, \ldots, x_{a_n}\}$ and $B = \{x_{b_1}, x_{b_2}, \ldots, x_{b_n}\}$

* $A$ and $B$ must be of same length, i.e., $|A| = |B|$.
* $\sum\limits_{i=1}^n (x_{a_i}+ x_{b_i}) = r$
* $\sum\limits_{i=1}^n (x_{a_i} - x_{b_i}) = s$

Please help Wet Shark determine how many possible subsequences $A$ and $B$ can exist. Because the number of choices may be big, output your answer modulo $10^{9} + 7 = 1000000007$.

*Note:*

* Two segments are different if there's exists at least one index $i$ such that element $x_i$ is present in exactly one of them.
* Both subsequences can overlap each other.
* Subsequences do not necessarily have to be distinct

## Input Format

The first line consists of 3 space-separated integers $m$, $r$, $s$, where $m$ denotes the length of the original array, $X$, and $r$ and $s$ are as defined above.   
The next line contains $m$ space-separated integers, $x_1, x_2, \ldots, x_m$ , representing the elements of $X$.

## Constraints

* $1 \le m \le 100$
* $0 \le r, s \le 2000$
* $1 \le x_i \le 2000$

## Output Format

Output total number of pairs of subsequences, $(A, B)$, satisfying the above conditions. As the number can be large, output it's modulo $10^9 + 7 = 1000000007$

## Sample Input 0

```
4 5 3
1 1 1 4
```

## Sample Output 0

```
3
```

## Explanation 0

For array [formula on the original problem](https://www.hackerrank.com/challenges/wet-shark-and-two-subsequences/problem) there are three pairs of subsequences:

1. [formula on the original problem](https://www.hackerrank.com/challenges/wet-shark-and-two-subsequences/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/wet-shark-and-two-subsequences/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/wet-shark-and-two-subsequences/problem)
