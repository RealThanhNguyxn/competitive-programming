# Minimum Height Triangle

[Original problem](https://www.hackerrank.com/challenges/lowest-triangle)

- **Difficulty:** Easy

Given integers $b$ and $a$, find the smallest integer $h$, such that there exists a triangle of height $h$, base $b$, having an area of at least $a$.

![image](images/184ed4e0631fd28dbd623dda24daf5326bae27abfc20bb8ab681192cdd8d87e1.jpg)

**Example**   
$b = 4$   
$a = 6$

The minimum height $h$ is $3$. One example is a triangle formed at points (0, 0), (4, 0), (2, 3).

**Function Description**

Complete the *lowestTriangle* function in the editor below.

*lowestTriangle* has the following parameters:

* *int b:* the base of the triangle
* *int a:* the minimum area of the triangle

**Returns**

* *int:* the minimum integer height to form a triangle with an area of at least $a$

## Input Format

There are two space-separated integers $b$ and $a$, on a single line.

## Constraints

* $1 \le b \leq 10^6$
* $1 \le a \le 10^6$

## Sample Input 0

```
2 2
```

## Sample Output 0

```
2
```

## Explanation 0

The task is to find the smallest integer height of the triangle with base [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem) and area at least [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem). It turns out, that there are triangles with height [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem), base [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem) and area [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem), for example a triangle with corners in the following points: [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem):

![image](images/12c260f7da326745a1c40a5707baea95970a78608daf47e941dec46c5c34922f.png)

It can be proved that there is no triangle with integer height smaller than [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem), base [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem) and area at least [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem).

## Sample Input 1

```
17 100
```

## Sample Output 1

```
12
```

## Explanation 1

The task is to find the smallest integer height of the triangle with base [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem) and area at least [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem). It turns out, that there are triangles with height [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem), base [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem) and area [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem), for example a triangle with corners in the following points: [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem).

![image](images/caa37a283574f91146cf816ae0961c49e7cef328fb990649273c2d179088eefe.png)

It can be proved that there is no triangle with integer height smaller than [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem), base [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem) and area at least [formula on the original problem](https://www.hackerrank.com/challenges/lowest-triangle/problem).
