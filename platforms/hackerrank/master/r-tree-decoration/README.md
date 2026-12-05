# Robanukkah Tree

[Original problem](https://www.hackerrank.com/challenges/r-tree-decoration)

- **Difficulty:** Hard

Robot Bender is celebrating Robanukkah, the most important holiday for robots.

He ~~stole~~ bought a Robanukkah tree, which is actually a common tree (i.e., a connected acyclic graph with $N$ vertices). He wants to decorate it with regular [polyhedrons](https://en.wikipedia.org/wiki/Polyhedron) by placing one regular polyhedron in each vertex.

A regular polyhedron is a convex polyhedron whose faces are identical regular polygons. There are five types of regular polyhedrons:

![](images/0f748a61c5c88f46a895a8b43cdba9049af737d9fd0f8905db7f844a716c83a6.jpg "hedron.jpg")

Bender has $F$ types of polyhedrons. All polyhedrons of the same type are indistinguishable by their shape. Bender has at least $N$ polyhedrons of each available type.

In addition, Bender has $K$ colors. He paints each face of each polyhedron in *one* of these colors.

Bender considers two polyhedrons to be *similar* if one of the following is true:

* They are of the same type.
* Some face of the first polyhedron and some face of the second polyhedron are painted with the same color.

Bender considers the decorated tree to be *beautiful* if any two adjacent vertices don't contain similar polyhedrons. In particular, any decoration of a one-vertex tree is beautiful.

Two polyhedrons are equally painted if it is possible to rotate and move one of them so that it coincides with the other *and* the coincided faces are painted in the same color.

Two decorations of the tree are the same if each vertex in both decorations has equally painted polyhedrons.

Can you help Bender find the number of ways he can decorate his tree beautifully? Find and print it modulo $10^9+9$.

## Input Format

The first line contains three space-separated integers denoting the respective values of $N$ (the number of vertices in the tree), $K$ (the number of available colors), and $F$ (the number of types of polyhedrons).   
The second line contains $F$ different space-separated numbers describing $f_1, \dots, f_F$, where $f_i$ is the number of faces of polyhedrons of the $i^{th}$ type. $f_i \in \{4,6,8,12,20\}$.   
The third line contains $N-1$ space-separated numbers describing $p_2, \dots, p_N$, where $p_i$ is index of parent of $i^{th}$ vertex. The root of the tree has index $1$.

**Note:** If the tree consists of only one vertex, the third line will be empty.

## Constraints

* $1 \le N \le 5 \times 10^4$
* $1 \le K \le 10^5$
* $1 \le F \le 5$

## Output Format

Print a single integer denoting the number of ways to decorate the tree modulo $10^9+9$.

## Sample Input

```
3 3 2
4 6
1 1
```

## Sample Output

```
408
```

## Explanation

![](images/744b1d40ed441217b26a7069e6d7e496ad224e1b4edcbf67dc214507bbed92d7.png)

Let's consider all ways to decorate the given Robanukkah tree:

1. Cube in the root, tetrahedrons in the leaves.   
   * All faces of the cube are painted in the same color (which can be chosen in [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways). Each tetrahedron can then be independently painted using one or two of the remaining colors, and there are [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways to do this. In total, there are [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways.
   * Faces of the cube are painted in exactly two colors (the pair of colors can be chosen in [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways). There are [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways to paint a cube using exactly two colors. The painting of tetrahedrons will be clearly defined: all faces of both of them should be painted in the leftover color. In total, [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways.
2. Tetrahedron in the root, cubes in the leaves.
   * All faces of the tetrahedron are painted in the same color (which can be chosen in [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways). Each cube can then be independently painted using one or two of the remaining colors, and there are [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways to do that. In total, [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways.
   * Faces of the tetrahedron are painted in exactly two colors (which can be chosen in [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways). There are [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways to paint the tetrahedron in exactly two colors. The painting of each cube will be clearly defined in that all faces of both of them should be painted in the leftover color. In total, [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem) ways.

In total, [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem).

**Note:** Your output must be modulo [formula on the original problem](https://www.hackerrank.com/challenges/r-tree-decoration/problem).
