# Bitwise Operators

[Original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c)

- **Difficulty:** Easy

In this challenge, you will use logical bitwise operators. All data is stored in its binary representation. The logical operators, and C language, use $1$ to represent true and $0$ to represent false. The logical operators compare bits in two numbers and return true or false, $0$ or $1$, for each bit compared.

* `Bitwise AND operator &` The output of bitwise AND is *1* if the corresponding bits of two operands is *1*. If either bit of an operand is *0*, the result of corresponding bit is evaluated to *0*. It is denoted by &.
* `Bitwise OR operator |` The output of bitwise OR is *1* if at least one corresponding bit of two operands is *1*. It is denoted by |.
* `Bitwise XOR (exclusive OR) operator ^` The result of bitwise XOR operator is *1* if the corresponding bits of two operands are opposite. It is denoted by $\oplus$.

For example, for integers 3 and 5,

```
3 = 00000011 (In Binary)
5 = 00000101 (In Binary)

AND operation        OR operation        XOR operation
  00000011             00000011            00000011
& 00000101           | 00000101          ^ 00000101
  ________             ________            ________
  00000001  = 1        00000111  = 7       00000110  = 6
```

You will be given an integer $n$, and a threshold, $k.  For each number$i$from$1$through$n$, find the maximum value of the logical and, or and xor when compared against all integers through$n$that are greater than$i$.  Consider a value only if the comparison returns a result less than$k$. Print the results of the and, or and exclusive or comparisons on separate lines, in that order.

**Example**   
$.  Print the results of the and, or and exclusive or comparisons on separate lines, in that order.  

**Example**$   
[formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)

The results of the comparisons are below:

```
a b   and or xor
1 2   0   3  3
1 3   1   3  2
2 3   2   3  1
```

For the `and` comparison, the maximum is $The results of the comparisons are below:

```
a b   and or xor
1 2   0   3  3
1 3   1   3  2
2 3   2   3  1
```

For the `and` comparison, the maximum is$. For the `or` comparison, none of the values is less than $.  For the `or` comparison, none of the values is less than$, so the maximum is $, so the maximum is$. For the `xor` comparison, the maximum value less than $.  For the `xor` comparison, the maximum value less than$ is $is$. The function should print:

```
2
0
2
```

**Function Description**

Complete the *calculate\_the\_maximum* function in the editor below.

*calculate\_the\_maximum* has the following parameters:

* *int n:* the highest number to consider
* *int k:* the result of a comparison must be lower than this number to be considered

**Prints**

Print the maximum values for the `and`, `or` and `xor` comparisons, each on a separate line.

## Input Format

The only line contains $2$ space-separated integers, $n$ and $k$.

## Constraints

* $2 \le n \le 10^3$
* $2 \le k \le n$

## Sample Input 0

```
5 4
```

## Sample Output 0

```
2
3
3
```

## Explanation 0

[formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)

All possible values of [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) are:

1. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
6. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
7. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
8. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
9. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)
10. [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem)

    * The maximum possible value of [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) that is also [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem), so we print [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) on first line.
    * The maximum possible value of [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) that is also [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem), so we print [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) on second line.
    * The maximum possible value of [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) that is also [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem), so we print [formula on the original problem](https://www.hackerrank.com/challenges/bitwise-operators-in-c/problem) on third line.
