# Chocolate Feast

[Original problem](https://www.hackerrank.com/challenges/chocolate-feast)

- **Difficulty:** Easy

Little Bobby loves chocolate. He frequently goes to his favorite $\text{5 & 10}$ store, Penny Auntie, to buy them. They are having a promotion at Penny Auntie. If Bobby saves enough wrappers, he can turn them in for a free chocolate.

**Example**   
$n = 15$   
$c = 3$   
$m = 2$

He has $15$ to spend, bars cost $3$, and he can turn in $2$ wrappers to receive another bar. Initially, he buys $5$ bars and has $5$ wrappers after eating them. He turns in $4$ of them, leaving him with $1$, for $2$ more bars. After eating those two, he has $3$ wrappers, turns in $2$ leaving him with $1$ wrapper and his new bar. Once he eats that one, he has $2$ wrappers and turns them in for another bar. After eating that one, he only has $1$ wrapper, and his feast ends. Overall, he has eaten $5 + 2 + 1 + 1 = 9$ bars.

**Function Description**

Complete the *chocolateFeast* function in the editor below.

chocolateFeast has the following parameter(s):

* *int n:* Bobby's initial amount of money
* *int c:* the cost of a chocolate bar
* *int m:* the number of wrappers he can turn in for a free bar

**Returns**

* *int:* the number of chocolates Bobby can eat after taking full advantage of the promotion

**Note**: Little Bobby will always turn in his wrappers if he has enough to get a free chocolate.

## Input Format

The first line contains an integer, $t$, the number of test cases to analyze.   
Each of the next $t$ lines contains three space-separated integers: $n$, $c$, and $m$. They represent money to spend, cost of a chocolate, and the number of wrappers he can turn in for a free chocolate.

## Constraints

* $1 \le t \le 1000$
* $2 \le n \le 10^5$
* $1 \le c \le n$
* $2 \le m \le n$

## Sample Input

```
STDIN   Function
-----   --------
3       t = 3 (test cases)
10 2 5  n = 10, c = 2, m = 5 (first test case)
12 4 4  n = 12, c = 4, m = 4 (second test case)
6 2 2   n = 6,  c = 2, m = 2 (third test case)
```

## Sample Output

```
6
3
5
```

## Explanation

Bobby makes the following [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) trips to the store:

1. He spends [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) on [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) chocolates at [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) apiece. He then eats them and exchanges all [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) wrappers to get [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) more. He eats [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) chocolates.
2. He spends his [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) on [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) chocolates at [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) apiece. He has [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) wrappers, but needs [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) to trade for his next chocolate. He eats [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) chocolates.
3. He spends [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) on [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) chocolates at [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) apiece. He then exchanges [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) of the [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) wrappers for [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) additional piece. Next, he uses his third leftover chocolate wrapper from his initial purchase with the wrapper from his trade-in to do a second trade-in for [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) more piece. At this point he has [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) wrapper left, which is not enough to perform another trade-in. He eats [formula on the original problem](https://www.hackerrank.com/challenges/chocolate-feast/problem) chocolates.
