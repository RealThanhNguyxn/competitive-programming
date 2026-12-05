# Type of Triangle

[Original problem](https://www.hackerrank.com/challenges/what-type-of-triangle)

- **Difficulty:** Easy

Write a query identifying the *type* of each record in the **TRIANGLES** table using its three side lengths. Output one of the following statements for each record in the table:

* **Equilateral**: It's a triangle with $3$ sides of equal length.
* **Isosceles**: It's a triangle with $2$ sides of equal length.
* **Scalene**: It's a triangle with $3$ sides of differing lengths.
* **Not A Triangle**: The given values of *A*, *B*, and *C* don't form a triangle.

## Input Format

The **TRIANGLES** table is described as follows:

![](images/3a0cbd4421d8c8e95fcab7937e022888a4b2cbffaa5bc5482a8db48d15ac8ed9.png)

Each row in the table denotes the lengths of each of a triangle's three sides.

## Sample Input

![](images/d2399fb9bad6d33906627d3b3814fd96fcab025f4bb2f1a8f62f6f664d4fc075.png)

## Sample Output

```
Isosceles
Equilateral
Scalene
Not A Triangle
```

## Explanation

Values in the tuple [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem) form an Isosceles triangle, because [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem).   
Values in the tuple [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem) form an Equilateral triangle, because [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem).
Values in the tuple [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem) form a Scalene triangle, because [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem).   
Values in the tuple [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem) cannot form a triangle because the combined value of sides [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem) is not larger than that of side [formula on the original problem](https://www.hackerrank.com/challenges/what-type-of-triangle/problem).
