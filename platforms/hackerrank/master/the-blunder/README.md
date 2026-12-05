# The Blunder

[Original problem](https://www.hackerrank.com/challenges/the-blunder)

- **Difficulty:** Easy

Samantha was tasked with calculating the average monthly salaries for all employees in the **EMPLOYEES** table, but did not realize her keyboard's $0$ key was broken until after completing the calculation. She wants your help finding the difference between her miscalculation (using salaries with any zeros removed), and the actual average salary.

Write a query calculating the amount of error (i.e.: $actual - miscalculated$ average monthly salaries), and round it up to the next integer.

## Input Format

The **EMPLOYEES** table is described as follows:

![](images/db6ea70037b5606c308511f52d47782a9220dfc85e217195a94b08d1ef1a0da3.png)

**Note:** *Salary* is per month.

## Constraints

$1000 \lt \text{Salary} \lt 10^5$.

## Sample Input

![](images/fc6ea19528ee09ce4f03b61ba26d212804e86b1fce53ec7de6ed434b22b26736.png)

## Sample Output

```
2061
```

## Explanation

The table below shows the salaries *without zeros* as they were entered by Samantha:

![](images/7ab9d8a3fd142d14c4795a5098b120339227da6370b2df0f75d14d1a663eee7a.png)

Samantha computes an average salary of [formula on the original problem](https://www.hackerrank.com/challenges/the-blunder/problem). The *actual* average salary is [formula on the original problem](https://www.hackerrank.com/challenges/the-blunder/problem).

The resulting error between the two calculations is [formula on the original problem](https://www.hackerrank.com/challenges/the-blunder/problem). Since it is equal to the integer [formula on the original problem](https://www.hackerrank.com/challenges/the-blunder/problem), it does not get rounded up.
