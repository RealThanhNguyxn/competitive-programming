# Utopian Tree

[Original problem](https://www.hackerrank.com/challenges/utopian-tree)

- **Difficulty:** Easy

The Utopian Tree goes through *2* cycles of growth every year. Each spring, it *doubles* in height. Each summer, its height increases by *1* meter.

A Utopian Tree sapling with a height of *1* meter is planted at the onset of spring. How tall will the tree be after $n$ growth cycles?

For example, if the number of growth cycles is $n = 5$, the calculations are as follows:

```
Period  Height
0          1
1          2
2          3
3          6
4          7
5          14
```

**Function Description**

Complete the *utopianTree* function in the editor below.

utopianTree has the following parameter(s):

* *int n*: the number of growth cycles to simulate

**Returns**

* *int:* the height of the tree after the given number of cycles

## Input Format

The first line contains an integer, $t$, the number of test cases.   
$t$ subsequent lines each contain an integer, $n$, the number of cycles for that test case.

## Constraints

$1 \le t \le 10$   
$0 \le n \le 60$

## Sample Input

```
3
0
1
4
```

## Sample Output

```
1
2
7
```

## Explanation

There are *3* test cases.

In the first case ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)), the initial height ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)) of the tree remains unchanged.

In the second case ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)), the tree doubles in height and is [formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem) meters tall after the spring cycle.

In the third case ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)), the tree doubles its height in spring ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem), [formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)), then grows a meter in summer ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem), [formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)), then doubles after the next spring ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem), [formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)), and grows another meter after summer ([formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem), [formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem)). Thus, at the end of 4 cycles, its height is [formula on the original problem](https://www.hackerrank.com/challenges/utopian-tree/problem) meters.
