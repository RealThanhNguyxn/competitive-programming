# Tara's Beautiful Permutations

[Original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations)

- **Difficulty:** Hard

Tara has an array, $A$, consisting of $n$ integers where each integer occurs *at most* $2$ times in the array.

Let's define $P$ to be a permutation of $A$ where $p_i$ is the $i^{th}$ element of permutation $P$. Tara thinks a permutation is *beautiful* if there is no index $i$ such that $p_i - p_{i+1} = 0$ where $i \in [0, n-1)$.

You are given $q$ queries where each query consists of some array $A$. For each $A$, help Tara count the number of possible beautiful permutations of the $n$ integers in $A$ and print the count, modulo $10^9 + 7$, on a new line.

**Note:** Two permutations, $P$ and $Q$, are considered to be *different* if and only if there exists an index $i$ such that $p_i \neq q_i$ and $i \in [0, n)$.

## Input Format

The first line contains a single integer, $q$, denoting the number of queries. The $2 \cdot q$ subsequent lines describe each query in the following form:

1. The first line contains an integer, $n$, denoting the number of elements in array $A$.
2. The second line contains $n$ space-separated integers describing the respective values of $a_0, a_1, \ldots, a_{n-1}$ in array $A$.

## Constraints

* $1 \le a_i \le 10^9$
* Each integer in $A$ can occur at most $2$ times.

For $40 \%$ of the maximum score:

* $1 \le q \le 100$
* $1 \le n \le 1000$
* The sum of $n$ over all queries does not exceed $10^4$.

For $100 \%$ of the maximum score:

* $1 \le q \le 100$
* $1 \le n \le 2000$

## Output Format

For each query, print the the number of possible beautiful permutations, modulo $10^9+7$, on a new line.

## Sample Input 0

```
3
3
1 1 2
2
1 2
4
1 2 2 1
```

## Sample Output 0

```
1
2
2
```

## Explanation 0

We perform the following [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) queries:

1. Array [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) and there is only one good permutation:   
   ![image](images/76275d8ca0744e32a64235c951f915d7c04afc3701ed520d8d48e23cd3dde3a9.png)   
   Thus, we print the result of [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) on a new line.
2. Array [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) and there are two good permutations:   
   ![image](images/e90d09f55a6e0a52882de8c6aff9b3331d5d5fc88551f7a2711cb201119b1030.png)   
   Thus, we print the result of [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) on a new line.
3. Array [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) and there are two good permutations:   
   ![image](images/8d57d34dec2e204508d2392e345a6143e526a84afacd9c99d489c0349d2c9079.png)   
   For demonstration purposes, the following two permutations are invalid (i.e., not good):   
   ![image](images/19b86dcb0999709313b0138e323d4c98c2eb14b7023a25375e5d33289aa4eafa.png)   
   Because we only want the number of good permutations, we print the result of [formula on the original problem](https://www.hackerrank.com/challenges/taras-beautiful-permutations/problem) on a new line.
