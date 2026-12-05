# Marc's Cakewalk

[Original problem](https://www.hackerrank.com/challenges/marcs-cakewalk)

- **Difficulty:** Easy

Marc loves cupcakes, but he also likes to stay fit. Each cupcake has a calorie count, and Marc can walk a distance to expend those calories. If Marc has eaten $j$ cupcakes so far, after eating a cupcake with $c$ calories he must walk *at least* $2^j \times c$ miles to maintain his weight.

**Example**   
$calorie = [5, 10, 7]$

If he eats the cupcakes in the order shown, the miles he will need to walk are $(2^0\times 5) + (2^1\times 10) + (2^2\times 7) = 5 + 20 + 28 = 53$. This is not the minimum, though, so we need to test other orders of consumption. In this case, our minimum miles is calculated as $(2^0\times 10) + (2^1\times 7) + (2^2 \times 5) = 10 + 14 + 20 = 44$.

Given the individual calorie counts for each of the cupcakes, determine the minimum number of miles Marc must walk to maintain his weight. Note that he can eat the cupcakes *in any order*.

**Function Description**

Complete the *marcsCakewalk* function in the editor below.

marcsCakewalk has the following parameter(s):

* *int calorie[n]:* the calorie counts for each cupcake

**Returns**

* *long:* the minimum miles necessary

## Input Format

The first line contains an integer $n$, the number of cupcakes in $calorie$.   
The second line contains $n$ space-separated integers, $calorie[i]$.

## Constraints

* $1 \le n \le 40$
* $1 \le c[i] \le 1000$

## Sample Input 0

```
3
1 3 2
```

## Sample Output 0

```
11
```

## Explanation 0

Let's say the number of miles Marc must walk to maintain his weight is [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem). He can minimize [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem) by eating the [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem) cupcakes in the following order:

1. Eat the cupcake with [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem) calories, so [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem).
2. Eat the cupcake with [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem) calories, so [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem).
3. Eat the cupcake with [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem) calories, so [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem).

We then print the final value of [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem), which is [formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem), as our answer.

## Sample Input 1

```
4
7 4 9 6
```

## Sample Output 1

```
79
```

## Explanation 1

[formula on the original problem](https://www.hackerrank.com/challenges/marcs-cakewalk/problem)
