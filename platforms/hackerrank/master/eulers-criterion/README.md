# Euler's Criterion

[Original problem](https://www.hackerrank.com/challenges/eulers-criterion)

- **Difficulty:** Easy

Your friend gives you an equation $A \equiv X^2 \pmod{M}$ and asks you to find an integer solution for $X$.

However, you know your friend's mischievous nature and suspect that there is no solution to such an equation. Thus, you first want to find out whether there is a solution to it.

You may find this link helpful: <http://mathworld.wolfram.com/EulersCriterion.html>

## Input Format

The first line contains the number of cases, $T$. $T$ lines follow, each containing two integers $A$ and $M$ separated by a single space.

## Constraints

* $0 < T \leq 10^5$
* $2 \leq M < 10^9$, $M$ is prime
* $0 \leq A < M$

## Output Format

Output $T$ lines, each containing one word: `YES`, if a solution exists and `NO` otherwise.

## Sample Input

```
2  
5 7  
4 7
```

## Sample Output

```
NO  
YES
```

## Explanation

In the second test case, we can take [formula on the original problem](https://www.hackerrank.com/challenges/eulers-criterion/problem), as [formula on the original problem](https://www.hackerrank.com/challenges/eulers-criterion/problem). Or we can take [formula on the original problem](https://www.hackerrank.com/challenges/eulers-criterion/problem), as [formula on the original problem](https://www.hackerrank.com/challenges/eulers-criterion/problem).

However there is no integer which gives [formula on the original problem](https://www.hackerrank.com/challenges/eulers-criterion/problem) modulo [formula on the original problem](https://www.hackerrank.com/challenges/eulers-criterion/problem) when squared.
