# 2D Array - DS

[Original problem](https://www.hackerrank.com/challenges/2d-array)

- **Difficulty:** Easy

Given a $6 \times 6$ 2D array, $arr$, an hourglass is a subset of values with indices falling in the following pattern:

```
a b c  
  d  
e f g
```

There are $16$ hourglasses in a $6 \times 6$ array. The $hourglass\ sum$ is the sum of the values in an hourglass. Calculate the hourglass sum for every hourglass in $arr$, then print the $maximum$ hourglass sum.

**Example**

$arr =$

```
-9 -9 -9  1 1 1 
 0 -9  0  4 3 2
-9 -9 -9  1 2 3
 0  0  8  6 6 0
 0  0  0 -2 0 0
 0  0  1  2 4 0
```

The $16$ hourglass sums are:

```
-63, -34, -9, 12, 
-10,   0, 28, 23, 
-27, -11, -2, 10, 
  9,  17, 25, 18
```

The highest hourglass sum is $28$ from the hourglass beginning at row $1$, column $2$:

```
0 4 3
  1
8 6 6
```

**Note:** If you have already solved the Java domain's *Java 2D Array* challenge, you may wish to skip this challenge.

**Function Description**

Complete the function $hourglassSum$ with the following parameter(s):

* $int\ arr[6][6]$: a 2-D array of integers

**Returns**

* $int$: the maximum hourglass sum

## Input Format

Each of the $6$ lines of inputs $arr[i]$ contains $6$ space-separated integers $arr[i][j]$.

## Constraints

* $-9 \le arr[i][j] \le 9$
* $0 \le i,j \le 5$

## Sample Input

```
1 1 1 0 0 0
0 1 0 0 0 0
1 1 1 0 0 0
0 0 2 4 4 0
0 0 0 2 0 0
0 0 1 2 4 0
```

## Sample Output

```
19
```

## Explanation

[formula on the original problem](https://www.hackerrank.com/challenges/2d-array/problem) contains the following hourglasses:

![image](images/db41b2ba503d59f1099d2b26088b4c90baa1dc880ad8dca6dff6e93d8c691a19.png)

The hourglass with the maximum sum ([formula on the original problem](https://www.hackerrank.com/challenges/2d-array/problem)) is:

```
2 4 4
  2
1 2 4
```
