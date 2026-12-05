# Flipping bits

[Original problem](https://www.hackerrank.com/challenges/flipping-bits)

- **Difficulty:** Easy

You will be given a list of 32 bit unsigned integers. Flip all the bits ($1 \rightarrow 0$ and $0 \rightarrow 1$) and return the result as an unsigned integer.

**Example**   
$n = 9_{10}$

$9_{10} = 1001_2$. We're working with 32 bits, so:

$00000000000000000000000000001001_2 = 9_{10}$   
$11111111111111111111111111110110_2 = 4294967286_{10}$

Return $4294967286$.

**Function Description**

Complete the *flippingBits* function in the editor below.

flippingBits has the following parameter(s):

* *int n:* an integer

**Returns**

* *int:* the unsigned decimal integer result

## Input Format

The first line of the input contains $q$, the number of queries.   
Each of the next $q$ lines contain an integer, $n$, to process.

## Constraints

$1 \le q \le 100$   
$0 \le n \lt 2^{32}$

## Sample Input 0

```
3
2147483647
1
0
```

## Sample Output 0

```
2147483648
4294967294
4294967295
```

## Explanation 0

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

## Sample Input 1

```
2
4
123456
```

## Sample Output 1

```
4294967291
4294843839
```

## Explanation 1

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

## Sample Input 2

```
3
0
802743475
35601423
```

## Sample Output 2

```
4294967295
3492223820
4259365872
```

## Explanation 2

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)

[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/flipping-bits/problem)
