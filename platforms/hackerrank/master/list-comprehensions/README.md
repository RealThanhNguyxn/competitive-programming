# List Comprehensions

[Original problem](https://www.hackerrank.com/challenges/list-comprehensions)

- **Difficulty:** Easy

Let's learn about list comprehensions! You are given three integers $x, y$ and $z$ representing the dimensions of a cuboid along with an integer $n$. Print a list of all possible coordinates given by $(i, j, k)$ on a 3D grid where the sum of $i + j + k$ is not equal to $n$. Here, $0 \le i \le x; 0 \le j \le y; 0 \le k \le z$. Please use list comprehensions rather than multiple loops, as a learning exercise.

**Example**   
$x = 1$   
$y = 1$   
$z = 2$   
$n = 3$

All permutations of $[i, j, k]$ are:   
$[[0, 0, 0], [0, 0, 1], [0, 0, 2], [0, 1, 0], [0, 1, 1], [0, 1, 2], [1, 0, 0], [1, 0, 1], [1, 0, 2], [1, 1, 0], [1, 1, 1], [1, 1, 2]]$.

Print an array of the elements that do not sum to $n = 3$.

$[[0, 0, 0], [0, 0, 1], [0, 0, 2], [0, 1, 0], [0, 1, 1], [1, 0, 0], [1, 0, 1], [1, 1, 0], [1, 1, 2]]$

## Input Format

Four integers $x, y, z$ and $n$, each on a separate line.

## Constraints

Print the list in lexicographic increasing order.

## Sample Input 0

```
1
1
1
2
```

## Sample Output 0

```
[[0, 0, 0], [0, 0, 1], [0, 1, 0], [1, 0, 0], [1, 1, 1]]
```

## Explanation 0

Each variable [formula on the original problem](https://www.hackerrank.com/challenges/list-comprehensions/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/list-comprehensions/problem) will have values of [formula on the original problem](https://www.hackerrank.com/challenges/list-comprehensions/problem) or [formula on the original problem](https://www.hackerrank.com/challenges/list-comprehensions/problem). All permutations of lists in the form [formula on the original problem](https://www.hackerrank.com/challenges/list-comprehensions/problem).   
Remove all arrays that sum to [formula on the original problem](https://www.hackerrank.com/challenges/list-comprehensions/problem) to leave only the valid permutations.

## Sample Input 1

```
2
2
2
2
```

## Sample Output 1

```
[[0, 0, 0], [0, 0, 1], [0, 1, 0], [0, 1, 2], [0, 2, 1], [0, 2, 2], [1, 0, 0], [1, 0, 2], [1, 1, 1], [1, 1, 2], [1, 2, 0], [1, 2, 1], [1, 2, 2], [2, 0, 1], [2, 0, 2], [2, 1, 0], [2, 1, 1], [2, 1, 2], [2, 2, 0], [2, 2, 1], [2, 2, 2]]
```
