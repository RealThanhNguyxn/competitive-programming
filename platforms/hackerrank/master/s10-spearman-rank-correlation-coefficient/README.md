# Day 7: Spearman's Rank Correlation Coefficient

[Original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient)

- **Difficulty:** Easy

**Objective**   
In this challenge, we practice calculating *Spearman's rank correlation coefficient*. Check out the [Tutorial](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/tutorial) tab for learning materials!

**Task**  
Given two $n$-element data sets, $X$ and $Y$, calculate the value of Spearman's rank correlation coefficient.

## Input Format

The first line contains an integer, $n$, denoting the number of values in data sets $X$ and $Y$.   
The second line contains $n$ space-separated real numbers (scaled to *at most* one decimal place) denoting data set $X$.   
The third line contains $n$ space-separated real numbers (scaled to *at most* one decimal place) denoting data set $Y$.

## Constraints

* $10 \le n \le 100$
* $1 \le x_{i} \le 500$, where $x_{i}$ is the $i^{th}$ value of data set $X$.
* $1 \le y_{i} \le 500$, where $y_{i}$ is the $i^{th}$ value of data set $Y$.
* Data set $X$ contains unique values.
* Data set $Y$ contains unique values.

## Output Format

Print the value of the Spearman's rank correlation coefficient, rounded to a scale of $3$ decimal places.

## Sample Input

```
10
10 9.8 8 7.8 7.7 1.7 6 5 1.4 2 
200 44 32 24 22 17 15 12 8 4
```

## Sample Output

```
0.903
```

## Explanation

We know that data sets [formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem) both contain unique values, so the rank of each value in each data set is unique. Because of this property, we can use the following formula to calculate the value of Spearman's rank correlation coefficient:
[formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem)
Here, [formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem) is the difference between ranks of each pair [formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem). The following table shows the calculation of [formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem):

![](images/b8140445ac448c561ca1959cf3390ccaf1803a1c7477faa18c211b2a6cb9b6cb.png)

Now, we find the value of the coefficient:
[formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem)

When rounded to a scale of three decimal places, we get [formula on the original problem](https://www.hackerrank.com/challenges/s10-spearman-rank-correlation-coefficient/problem) as our final answer.
