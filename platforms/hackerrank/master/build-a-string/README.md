# Build a String

[Original problem](https://www.hackerrank.com/challenges/build-a-string)

- **Difficulty:** Hard

Greg wants to build a string, $S$ of length $N$. Starting with an empty string, he can perform $2$ operations:

1. Add a character to the end of $S$ for $A$ dollars.
2. Copy any substring of $S$, and then add it to the end of $S$ for $B$ dollars.

Calculate minimum amount of money Greg needs to build $S$.

## Input Format

The first line contains number of testcases $T$.

The $2 \times T$ subsequent lines each describe a test case over $2$ lines:   
The first contains $3$ space-separated integers, $N$, $A$ , and $B$, respectively.   
The second contains $S$ (the string Greg wishes to build).

**Constraints**

* $1 \le T \le 3$
* $1 \le N \le 3 \times 10^4$
* $1 \le A,B \le 10000$
* $S$ is composed of lowercase letters only.

## Output Format

On a single line for each test case, print the minimum cost (as an integer) to build $S$.

## Sample Input

```
2
9 4 5
aabaacaba
9 8 9
bacbacacb
```

## Sample Output

```
26
42
```

## Explanation

*Test Case 0:*   
[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) ""; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Copy and append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Copy and append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)

Summing each cost, we get [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem), so our output for *Test Case 1* is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem).

*Test Case 1:*   
[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) ""; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Copy and append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)   
Copy and append "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem) "[formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)"; cost is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem)

Summing each cost, we get [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem), so our output for *Test Case 2* is [formula on the original problem](https://www.hackerrank.com/challenges/build-a-string/problem).
