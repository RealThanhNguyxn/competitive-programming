# The Power Sum

[Original problem](https://www.hackerrank.com/challenges/the-power-sum)

- **Difficulty:** Medium

Find the number of ways that a given integer, $X$, can be expressed as the sum of the $N^{th}$ powers of unique, natural numbers.

For example, if $X=13$ and $N=2$, we have to find all combinations of unique squares adding up to $13$. The only solution is $2^2+3^2$.

**Function Description**

Complete the *powerSum* function in the editor below. It should return an integer that represents the number of possible combinations.

powerSum has the following parameter(s):

* *X*: the integer to sum to
* *N*: the integer power to raise numbers to

## Input Format

The first line contains an integer $X$.   
The second line contains an integer $N$.

## Constraints

* $1 \le X \le 1000$
* $2 \le N \le 10$

## Output Format

Output a single integer, the number of possible combinations caclulated.

## Sample Input 0

```
10
2
```

## Sample Output 0

```
1
```

## Explanation 0

If [formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem), we need to find the number of ways that [formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem) can be represented as the sum of squares of unique numbers.

[formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem)

This is the only way in which [formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem) can be expressed as the sum of unique squares.

## Sample Input 1

```
100
2
```

## Sample Output 1

```
3
```

## Explanation 1

[formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem)

## Sample Input 2

```
100
3
```

## Sample Output 2

```
1
```

## Explanation 2

[formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem) can be expressed as the sum of the cubes of [formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem).   
[formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem). There is no other way to express [formula on the original problem](https://www.hackerrank.com/challenges/the-power-sum/problem) as the sum of cubes.
