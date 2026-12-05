# Box Operations

[Original problem](https://www.hackerrank.com/challenges/box-operations)

- **Difficulty:** Expert

Alice purchased an array of $n$ wooden boxes that she indexed from $0$ to $n-1$. On each box $i$, she writes an integer that we'll refer to as $box_i$.

Alice wants you to perform $q$ *operations* on the array of boxes. Each operation is in one of the following forms:

(Note: For each type of operations, $l \le i \le r$)

* `1 l r c`: Add $c$ to each $box_i$. Note that $c$ can be negative.
* `2 l r d`: Replace each $box_i$ with $\left\lfloor\frac{box_i}{d}\right\rfloor$.
* `3 l r`: Print the minimum value of any $box_i$.
* `4 l r`: Print the sum of all $box_i$.

Recall that $\left\lfloor x \right\rfloor$ is the maximum integer $y$ such that $y \le x$ (e.g., $\left\lfloor -2.5 \right\rfloor = -3$ and $\left\lfloor -7 \right\rfloor = -7$).

Given $n$, the value of each $box_i$, and $q$ operations, can you perform all the operations efficiently?

## Input Format

The first line contains two space-separated integers denoting the respective values of $n$ (the number of boxes) and $q$ (the number of operations).   
The second line contains $n$ space-separated integers describing the respective values of $box_0, box_1, \ldots, box_{n-1}$ (i.e., the integers written on each box).   
Each of the $q$ subsequent lines describes an *operation* in one of the four formats defined above.

## Constraints

* $1 \le n, q \le 10^5$
* $-10^9 \le box_i \le 10^9$
* $0 \le l \le r \le n-1$
* $-10^4 \le c \le 10^4$
* $2 \le d \le 10^9$

## Output Format

For each operation of type $3$ or type $4$, print the answer on a new line.

## Sample Input 0

```
10 10
-5 -4 -3 -2 -1 0 1 2 3 4
1 0 4 1
1 5 9 1
2 0 9 3
3 0 9
4 0 9
3 0 1
4 2 3
3 4 5
4 6 7
3 8 9
```

## Sample Output 0

```
-2
-2
-2
-2
0
1
1
```

## Explanation 0

Initially, the array of boxes looks like this:

![image](images/b350ca971de09ce9aea0f1020d3b4c1c18797ec5ff4862acefc01460f15ecafa.png)

We perform the following sequence of operations on the array of boxes:

1. The first operation is `1 0 4 1`, so we add [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) to each [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) where [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem):   
   ![image](images/7a352e9ba4f8a5704f631a49aa6b2fcb3bb161837ea578434feb50e8e1174698.png)
2. The second operation is `1 5 9 1`, so we add [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) to each [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) where [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem):   
   ![image](images/28760462369cbaf092aefcf7f77f6decff7f859e18dd4d5bc573f25bf757ef36.png)
3. The third operation is `2 0 9 3`, so we divide each [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) where [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) by [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) and take the floor:   
   ![image](images/5b33c1824e485898355d247f98826282f4444aa154e2223b99106f076ac07370.png)
4. The fourth operation is `3 0 9`, so we print the minimum value of [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) for [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem), which is the result of [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem).
5. The fifth operation is `4 0 9`, so we print the sum of [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem) for [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem), which is the result of [formula on the original problem](https://www.hackerrank.com/challenges/box-operations/problem).

... and so on.
