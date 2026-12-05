# Greedy Florist

[Original problem](https://www.hackerrank.com/challenges/greedy-florist)

- **Difficulty:** Medium

A group of friends want to buy a bouquet of flowers. The florist wants to maximize his number of *new* customers and the money he makes. To do this, he decides he'll multiply the price of each flower by the number of that customer's previously purchased flowers plus $1$. The first flower will be original price, $(0+1)\times\text{original price}$, the next will be $(1 + 1)\times\text{original price}$ and so on.

Given the size of the group of friends, the number of flowers they want to purchase and the original prices of the flowers, determine the minimum cost to purchase all of the flowers. The number of flowers they want equals the length of the $c$ array.

**Example**   
$c = [1, 2, 3, 4]$   
$k = 3$

The length of $c = 4$, so they want to buy $4$ flowers total. Each will buy one of the flowers priced $[2, 3, 4]$ at the original price. Having each purchased $x=1$ flower, the first flower in the list, $c[0]$, will now cost $(current\text{ } purchase + previous\text{ }purchases) \times c[0] = (1+1) \times 1 = 2$. The total cost is $2 + 3 + 4 + 2= 11$.

**Function Description**

Complete the *getMinimumCost* function in the editor below.

getMinimumCost has the following parameter(s):

* *int c[n]:* the original price of each flower
* *int k:* the number of friends

**Returns**   
- *int:* the minimum cost to purchase all flowers

## Input Format

The first line contains two space-separated integers $n$ and $k$, the number of flowers and the number of friends.   
The second line contains $n$ space-separated positive integers $c[i]$, the original price of each flower.

## Constraints

* $1 \le n, k \le 100$
* $1 \leq c[i] \leq 10^6$
* $answer \lt 2^{31}$
* $0 \leq i \lt n$

## Sample Input 0

```
3 3
2 5 6
```

## Sample Output 0

```
13
```

## Explanation 0

There are [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) flowers with costs [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) people in the group. If each person buys one flower, the total cost of prices paid is [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) dollars. Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) as our answer.

## Sample Input 1

```
3 2
2 5 6
```

## Sample Output 1

```
15
```

## Explanation 1

There are [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) flowers with costs [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) people in the group. We can minimize the total purchase cost like so:

1. The first person purchases [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) flowers in order of decreasing price; this means they buy the more expensive flower ([formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem)) first at price [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) dollars and the less expensive flower ([formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem)) second at price [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) dollars.
2. The second person buys the most expensive flower at price [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) dollars.

We then print the sum of these purchases, which is [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem), as our answer.

## Sample Input 2

```
5 3
1 3 5 7 9
```

## Sample Output 2

```
29
```

## Explanation 2

The friends buy flowers for [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem), [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem), [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem) for a cost of [formula on the original problem](https://www.hackerrank.com/challenges/greedy-florist/problem).
