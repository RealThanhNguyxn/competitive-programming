# Sherlock and Array

[Original problem](https://www.hackerrank.com/challenges/sherlock-and-array)

- **Difficulty:** Easy

Watson gives Sherlock an array of integers. His challenge is to find an element of the array such that the sum of all elements to the left is equal to the sum of all elements to the right.

**Example**

$arr = [5, 6, 8, 11]$

$8$ is between two subarrays that sum to $11$.

$arr = [1]$

The answer is $[1]$ since left and right sum to $0$.

You will be given arrays of integers and must determine whether there is an element that meets the criterion. If there is, return `YES`. Otherwise, return `NO`.

**Function Description**

Complete the *balancedSums* function in the editor below.

balancedSums has the following parameter(s):

* *int arr[n]:* an array of integers

**Returns**

* *string:* either `YES` or `NO`

## Input Format

The first line contains $T$, the number of test cases.

The next $T$ pairs of lines each represent a test case.   
- The first line contains $n$, the number of elements in the array $arr$.   
- The second line contains $n$ space-separated integers $arr[i]$ where $0 \le i < n$.

## Constraints

$1 \le T \le 10$   
$1 \le n \le 10^5$   
$1 \le arr[i] \le 2 \times 10^4$   
$0 \le i < n$

## Sample Input 0

```
2
3
1 2 3
4
1 2 3 3
```

## Sample Output 0

```
NO
YES
```

## Explanation 0

For the first test case, no such index exists.   
For the second test case, [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem), therefore index [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem) satisfies the given conditions.

## Sample Input 1

```
3
5
1 1 4 1 1
4
2 0 0 0
4
0 0 2 0
```

## Sample Output 1

```
YES
YES
YES
```

## Explanation 1

In the first test case, [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem) is between two subarrays summing to [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem).   
In the second case, [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem) is between two subarrays summing to [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem).   
In the third case, [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem) is between two subarrays summing to [formula on the original problem](https://www.hackerrank.com/challenges/sherlock-and-array/problem).
