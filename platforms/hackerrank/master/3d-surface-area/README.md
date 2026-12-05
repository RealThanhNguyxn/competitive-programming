# 3D Surface Area

[Original problem](https://www.hackerrank.com/challenges/3d-surface-area)

- **Difficulty:** Medium

Madison is a little girl who is fond of toys. Her friend Mason works in a toy manufacturing factory . Mason has a 2D board $A$ of size $H \times W$ with $H$ rows and $W$ columns. The board is divided into cells of size $1 \times 1$ with each cell indicated by its coordinate $(i, j)$. The cell $(i, j)$ has an integer $A_{ij}$ written on it. To create the toy Mason stacks $A_{ij}$ number of cubes of size $1 \times 1 \times 1$ on the cell $(i, j)$.

Given the description of the board showing the values of $A_{ij}$ and that the price of the toy is equal to the 3d surface area find the price of the toy.

## Input Format

The first line contains two space-separated integers $H$ and $W$ the height and the width of the board respectively.

The next $H$ lines contains $W$ space separated integers. The $j^{th}$ integer in $i^{th}$ line denotes $A_{ij}$.

## Constraints

* $1 \le H, W \le 100$
* $1 \le A_{i,j} \le 100$

## Output Format

Print the required answer, i.e the price of the toy, in one line.

## Sample Input 0

```
1 1
1
```

## Sample Output 0

```
6
```

## Explanation 0

![image](images/8529765859b887bea0a054dd8752ed4db107e0c9894607f34980f0a7c34690e3.png)
The surface area of [formula on the original problem](https://www.hackerrank.com/challenges/3d-surface-area/problem) cube is 6.

## Sample Input 1

```
3 3
1 3 4
2 2 3
1 2 4
```

## Sample Output 1

```
60
```

## Explanation 1

![image](images/65b2e5d265225a5153a29ccf7a77e6209e4b6eef3b1a9e543c70542ae86ed46a.png)

The object is rotated so the front row matches column 1 of the input, heights 1, 2, and 1.

* The front face is 1 + 2 + 1 = 4 units in area.
* The top is 3 units.
* The sides are 4 units.
* None of the rear faces are exposed.
* The underside is 3 units.

The front row contributes 4 + 3 + 4 + 3 = 14 units to the surface area.
