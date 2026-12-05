# Period

[Original problem](https://www.hackerrank.com/challenges/period)

- **Difficulty:** Hard

You are given 2 integers **a** and **b**. Let a number be defined as
![image1](images/34d617e9daca4995992f7aa2c7470ab5814dff6b77563e71f03131a1897683cc.png). As we know ![image1](images/34d617e9daca4995992f7aa2c7470ab5814dff6b77563e71f03131a1897683cc.png) will be an irrational number when b is non-zero. In this problem, we call it the AC number. We define

![Image2](images/8fe7f51f43e494ead005141e24c31268c54d2a79f45c6db9a38467134c2083c8.png) (where x an integer)  
  
 and the operation ![Image3](images/76bdcbbf8a5fcbb8d34d4943e1cd966e00b313d71089530aaedbfb0fc19a6ea1.png) on AC number as:

![Image4](images/1a5cae5fc99cafd3d4d6cb5457d84b0dded98f13c6c3cdafb2746ddbbecd38c1.png)

This problem is to find the smallest positive integer **n**, such that:

![Image5](images/6c70c3e20011fc06b927bd2d45d6a96b54c7afdcfcadbbeab406ba1c2950c571.png)

We call the integer **n** as period. You are given **a**, **b** and **m**. Can you figure out the period?

**Input Format**   
The first line of the input contains a single integer T denoting the number of test-cases.   
T lines follow, each containing 3 integers - a, b and m separated by a single space.

**Output Format**   
Output the Period if it exists, otherwise output "-1" (quotes only for reference)

**Constraints**   
1 ≤ T ≤ 300   
5 ≤ m ≤ 10<sup>7</sup>   
0 ≤ a, b < m

**Sample Input #00**

```
4
0 0 13
1 0 7
3 0 10007
1 1 19
```

**Sample Output #00**

```
-1
1
5003
18
```

**Explanation #00**

For the 1st test-case, no amount of operation ⊗ on a = 0, b = 0 gives 1 on the RHS. Hence the answer is -1.   
When a = 1, b = 0, we have 1 for n = 1.   
On repeated operations, the third and the fourth testcases sum to 1 for n = 5003 and n = 18 respectively.
