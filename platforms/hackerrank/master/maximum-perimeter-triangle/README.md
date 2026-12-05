# Maximum Perimeter Triangle

[Original problem](https://www.hackerrank.com/challenges/maximum-perimeter-triangle)

- **Difficulty:** Easy

Given an array of stick lengths, use $3$ of them to construct a [non-degenerate triangle](https://en.wikipedia.org/wiki/Degeneracy_(mathematics)#Triangle) with the maximum possible perimeter. Return an array of the lengths of its sides as $3$ integers in non-decreasing order.

If there are several valid triangles having the maximum perimeter:

1. Choose the one with the *longest maximum side*.
2. If more than one has that maximum, choose from them the one with the *longest minimum side*.
3. If more than one has that maximum as well, print any one them.

If no non-degenerate triangle exists, return $[-1]$.

**Example**   
$sticks = [1, 2, 3, 4, 5, 10]$

The triplet $(1,2,3)$ will not form a triangle. Neither will $(4,5,10)$ or $(2,3,5)$, so the problem is reduced to $(2,3,4)$ and $(3,4,5)$. The longer perimeter is $3+4+5=12$.

**Function Description**

Complete the *maximumPerimeterTriangle* function in the editor below.

maximumPerimeterTriangle has the following parameter(s):

* *int sticks[n]:* the lengths of sticks available

**Returns**

* *int[3] or int[1]:* the side lengths of the chosen triangle in non-decreasing order or -1

## Input Format

The first line contains single integer $n$, the size of array $sticks$.   
The second line contains $n$ space-separated integers $sticks[i]$, each a stick length.

## Constraints

* $3 \le n \le 50$
* $1 \le sticks[i] \le 10^9$

## Sample Input 0

```
5
1 1 1 3 3
```

## Sample Output 0

```
1 3 3
```

## Explanation 0

There are [formula on the original problem](https://www.hackerrank.com/challenges/maximum-perimeter-triangle/problem) possible unique triangles:

1. [formula on the original problem](https://www.hackerrank.com/challenges/maximum-perimeter-triangle/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/maximum-perimeter-triangle/problem)

The second triangle has the largest perimeter, so we print its side lengths on a new line in non-decreasing order.

## Sample Input 1

```
3
1 2 3
```

## Sample Output 1

```
-1
```

## Explanation 1

The triangle [formula on the original problem](https://www.hackerrank.com/challenges/maximum-perimeter-triangle/problem) is degenerate and thus can't be constructed, so we print `-1` on a new line.

## Sample Input 2

```
6
1 1 1 2 3 5
```

## Sample Output 2

```
1 1 1
```

## Explanation 2

The triangle (1,1,1) is the only valid triangle.
