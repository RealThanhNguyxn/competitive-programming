# New Year Present

[Original problem](https://www.hackerrank.com/challenges/newyear-present)

- **Difficulty:** Hard

Nina received an odd New Year's present from a student: a set of $n$ unbreakable sticks. Each stick has a length, $l$, and the length of the $i^{th}$ stick is $l_{i-1}$. Deciding to turn the gift into a lesson, Nina asks her students the following:

How many ways can you build a square using *exactly $6$* of these unbreakable sticks?

*Note:* Two ways are distinct if they use at least one different stick. As there are [$\binom{n}{6}$](https://en.wikipedia.org/wiki/Binomial_coefficient) choices of sticks, we must determine which combinations of sticks can build a square.

## Input Format

The first line contains an integer, $n$, denoting the number of sticks. The second line contains $n$ space-separated integers $l_0, l_1, \ldots, l_{n-2}, l_{n-1}$ describing the length of each stick in the set.

## Constraints

* $6 \leq n \leq 3000$
* $1 \leq l_i \leq 10^7$

## Output Format

On a single line, print an integer representing the number of ways that $6$ unbreakable sticks can be used to make a square.

**Sample Input 0**

```
8
4 5 1 5 1 9 4 5
```

**Sample Output 0**

```
3
```

**Sample Input 1**

```
6
1 2 3 4 5 6
```

**Sample Output 1**

```
0
```

## Explanation

**Sample 0**   
Given [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) sticks ([formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)), the only possible side length for our square is [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem). We can build square [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) in [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) different ways:

1. [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)

In order to build a square with side length [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) using *exactly* [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) sticks, [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) must always build two of the sides. For the remaining two sides, you must choose [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) of the remaining [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) sticks of length [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) ([formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)).

**Sample 1**   
We have to use all [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) sticks, making the largest stick length ([formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)) the minimum side length for our square. No combination of the remaining sticks can build [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) more sides of length [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) (total length of all other sticks is [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem) and we need at least length [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem)), so we print [formula on the original problem](https://www.hackerrank.com/challenges/newyear-present/problem).
