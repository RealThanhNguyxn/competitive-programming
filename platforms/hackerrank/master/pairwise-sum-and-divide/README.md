# Pairwise Sum and Divide

[Original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide)

- **Difficulty:** Hard

You are given an array of numbers. Let us denote the array with [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem). Your task is very simple. You need to find the value returned by the function [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem).

```
fun(A)
    sum = 0
    for i = 1 to A.length
        for j = i+1 to A.length
            sum = sum + Floor((A[i]+A[j])/(A[i]*A[j])) 
    return sum
```

In short, this function takes all distinct pairs of indexes from the array and adds the value [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem) to the sum. Your task is to find the sum.

**Note:** [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem) is the integer division function.

**Input Format**   
The first line contains [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem), the number of test cases to follow.

Each test case contains two lines: the first line contains [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem), the size of the array, and the second line contains [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem) integers separated by spaces.

**Output Format**   
The output should contain exactly [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem) lines where the [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem) line contains the answer for the [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem) test case.

**Constraints**   
[formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem)

**Sample Input**

```
2
3
4 2 3
3
1 4 1
```

**Sample Output**

```
0
4
```

**Explanation**   
*First Test Case:* [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem)   
*Second Test Case:* [formula on the original problem](https://www.hackerrank.com/challenges/pairwise-sum-and-divide/problem)
