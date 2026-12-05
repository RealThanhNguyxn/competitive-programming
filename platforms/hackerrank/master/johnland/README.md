# Roads in HackerLand

[Original problem](https://www.hackerrank.com/challenges/johnland)

- **Difficulty:** Medium

John lives in HackerLand, a country with $N$ cities and $M$ bidirectional roads. Each of the roads has a distinct length, and each length is a *power of two* (i.e., $2$ raised to some exponent). It's possible for John to reach any city from any other city.

Given a map of HackerLand, can you help John determine the sum of the minimum distances between each pair of cities? Print your answer in [binary representation](https://en.wikipedia.org/wiki/Binary_number#Representation).

## Input Format

The first line contains two space-seperated integers denoting $N$ (the number of cities) and $M$ (the number of roads), respectively.   
Each line $i$ of the $M$ subsequent lines contains the respective values of $A_i$, $B_i$, and $C_i$ as three space-separated integers. These values define a bidirectional road between cities $A_i$ and $B_i$ having length $2^{C_i}$.

## Constraints

* $1 \le N \le 10^5$
* $1 \le M \le 2 \times 10^5$
* $1 \le A_i,B_i \le N$, $A_i \ne B_i$
* $0 \le C_i < M$
* If $i \ne j$, then $C_i \ne C_j$.

## Output Format

Find the sum of minimum distances of each pair of cities and print the answer in [binary representation](https://en.wikipedia.org/wiki/Binary_number#Representation).

## Sample Input

```
5 6
1 3 5
4 5 0
2 1 3
3 2 1
4 3 4
4 2 2
```

## Sample Output

```
1000100
```

## Explanation

In the sample, the country looks like this:

![image](images/91f1273762d27b09f2d318a2f639f0a148f9bb94efa039da0ebf21a441fd632b.png)

Let [formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem) be the minimum distance between city [formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem) and city [formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem).

[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)  
[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/johnland/problem)
