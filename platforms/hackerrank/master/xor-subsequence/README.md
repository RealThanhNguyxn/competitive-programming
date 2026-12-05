# XOR Subsequences

[Original problem](https://www.hackerrank.com/challenges/xor-subsequence)

- **Difficulty:** Advanced

Consider an array, $A$, of $n$ integers ($A = a_0, a_1, \ldots, a_{n-1}$).
We take all consecutive subsequences of integers from the array that satisfy the following:

$$
\{a_i, a_{i+1}, \ldots, a_{j-1}, a{j}\} \text{, where } 0 \le i \le j \lt n
$$

For example, if $n = 3$ our subsequences will be:

1. $a_0$
2. $a_1$
3. $a_2$
4. $a_0, a_1$
5. $a_1, a_2$
6. $a_0, a_1, a_2$

For each subsequence, we apply the bitwise *XOR* ($\oplus$) operation on all the integers and record the resultant value. Since there are $n \times \frac{(n + 1)}{2}$ subsequences, this will result in $n \times \frac{(n + 1)}{2}$ numbers.

Given array $A$, find the XOR sum of every subsequence of $A$ and determine the frequency at which each number occurs. Then print the number and its respective frequency as two space-separated values on a single line.

## Input Format

The first line contains an integer, $n$, denoting the size of the array.   
Each line $i$ of the $n$ subsequent lines contains a single integer describing element $a_i$.

## Constraints

* $1 \le n \le 10^5$
* $1 \le a_i \lt 2^{16}$

## Output Format

Print $2$ space-separated integers on a single line. The first integer should be the number having the highest frequency, and the second integer should be the number's frequency (i.e., the number of times it appeared). If there are multiple numbers having maximal frequency, choose the smallest one.

## Sample Input 0

```
4
2
1
1
3
```

## Sample Output 0

```
1 3
```

## Explanation 0

Let's find the XOR sum for all consecutive subsequences. We'll refer to the frequency of some number [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem) as [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and keep a running sum for each frequency:

1. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
6. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
7. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
8. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
9. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)
10. [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), frequencies: [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem)

Our maximal frequency is [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and the integers [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem) all have this frequency. Because more than one integer has this frequency, we choose the smallest one, which is [formula on the original problem](https://www.hackerrank.com/challenges/xor-subsequence/problem). We then print the respective smallest number having the maximal frequency and the maximal frequency as a single line of space-separated values.
