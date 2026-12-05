# Combo Meal

[Original problem](https://www.hackerrank.com/challenges/combo-meal)

- **Difficulty:** Easy

A fast-food chain menu is selling a burger, a can of soda, and a combo meal containing a burger and a can of soda, at prices known to you.

They have chosen the selling price for each item by first determining the *total cost* of making the individual items and then adding a *fixed* value to it, representing their *profit*. Assume that the cost of making a regular burger is fixed and the cost of making a regular soda is fixed.

For example, if the cost of making a regular burger is $206$, the cost of making a regular soda is $145$ and the fixed profit is $69$, then the fast-food chain will set selling prices as:

![image](images/b74373400094383b836063574d492ae2099b5293e8cd4e91a520bb2b3bf4dff5.png)

Given the price of a burger, a can of soda and a combo meal on the menu, your task is to compute the fixed profit.

Complete the function named `profit` which takes in three integers denoting selling price of a burger, a can of soda and a combo meal respectively, and returns an integer denoting the fixed profit.

## Input Format

The first line contains $t$, the number of scenarios. The following lines describe the scenarios.

Each scenario is described by a single line containing three space-separated integers, $b$, $s$ and $c$, denoting how much a burger, a can of soda and a combo meal cost respectively.

## Constraints

* $1 \le t \le 100$
* $3 \le c \le 2000$
* $2 \le b, s < c$
* It is guaranteed that the cost of making each item and the profit are positive.

## Output Format

For each scenario, print a single line containing a single integer denoting the profit that the fast-food chain gets from every purchase. It is guaranteed that the answer is positive.

## Sample Input 0

```
3
275 214 420
6 9 11
199 199 255
```

## Sample Output 0

```
69
4
143
```

## Explanation 0

Case 1: Refer to the problem statement for this case.

Case 2: The selling price of a burger is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), soda is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), and combo meal is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem). If the cost to make a burger is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), the cost to make a can of soda is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem) and the fixed profit is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), you can verify the given selling prices as, [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem). Hence, the answer is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem).

Case 3: The selling price of a burger is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), soda is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), and combo meal is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem). If the cost to make a burger is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), the cost to make a can of soda is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem) and the fixed profit is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem), you can verify the given selling prices as, [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem). Hence, the answer is [formula on the original problem](https://www.hackerrank.com/challenges/combo-meal/problem).
