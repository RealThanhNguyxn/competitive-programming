# Yet Another KMP Problem

[Original problem](https://www.hackerrank.com/challenges/kmp-problem)

- **Difficulty:** Hard

This challenge uses the famous [KMP algorithm](https://en.wikipedia.org/wiki/Knuth%E2%80%93Morris%E2%80%93Pratt_algorithm). It isn't really important to understand how KMP works, but you should understand what it calculates.

A KMP algorithm takes a string, $S$, of length $N$ as input. Let's assume that the characters in $S$ are indexed from $1$ to $N$; for every prefix of $S$, the algorithm calculates the length of its longest valid [border](http://algorithmsforcontests.blogspot.com/2012/08/borders-of-string.html) in linear complexity. In other words, for every $i$ (where $1 \le i \le N$) it calculates the largest $l$ (where $0 \le l \le i-1$) such that for every $p$ (where $1 \le p \le l$) there is $S[p]=S[i-l+p]$.

Here is an implementation example of KMP:

```
kmp[1] = 0;
for (i = 2; i <= N; i = i + 1){
    l = kmp[i - 1];
    while (l > 0 && S[i] != S[l + 1]){
        l = kmp[l];
    }
    if (S[i] == S[l + 1]){
        kmp[i] = l + 1;
    }
    else{
        kmp[i] = 0;
    }
}
```

Given a sequence $x_1,x_2, \ldots, x_{26}$, construct a string, $S$, that meets the following conditions:

1. The frequency of letter '$a$' in $S$ is exactly $x_1$, the frequency of letter '$b$' in $S$ is exactly $x_2$, and so on.
2. Let's assume characters of $S$ are numbered from $1$ to $N$, where $\sum\limits_{i=1}^n x_{i}=N$. We apply the KMP algorithm to $S$ and get a table, $kmp$, of size $N$. You must ensure that the sum of $kmp[i]$ for all $i$ is minimal.

If there are multiple strings which fulfill the above conditions, print the [lexicographically](https://en.wikipedia.org/wiki/Lexicographical_order) smallest one.

## Input Format

A single line containing $26$ space-separated integers describing sequence $x$.

## Constraints

* The sum of all $x_i$ will be a positive integer $\le 10^6$.

## Output Format

Print a single string denoting $S$.

## Sample Input

```
2 2 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
```

## Sample Output

```
aabb
```

## Explanation

The output string must have two '[formula on the original problem](https://www.hackerrank.com/challenges/kmp-problem/problem)' and two '[formula on the original problem](https://www.hackerrank.com/challenges/kmp-problem/problem)'. There are several such strings but we must ensure that sum of [formula on the original problem](https://www.hackerrank.com/challenges/kmp-problem/problem) for all [formula on the original problem](https://www.hackerrank.com/challenges/kmp-problem/problem) is minimal. See the figure below:

![](https://s3.amazonaws.com/hr-challenge-images/9000/1461902702-42eba44de8-kmp1.png "kmp(1).png")

The minimum sum is [formula on the original problem](https://www.hackerrank.com/challenges/kmp-problem/problem). Among all the strings that satisfy both the condition, "aabb" is the lexicographically smallest.
