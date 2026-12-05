# HackerRank City

[Original problem](https://www.hackerrank.com/challenges/hr-city)

- **Difficulty:** Medium

HackerRank-city is an acyclic connected graph (or [tree](https://en.wikipedia.org/wiki/Tree_%28graph_theory%29)). Its not an ordinary place, the construction of the whole tree takes place in $N$ steps. The process is described below:

* It initially has $1$ node.
* At each step, you must create $3$ duplicates of the current tree, and create $2$ new nodes to connect all $4$ copies in the following **`H`** shape:

![](images/e0e82c6d13497345540a4b6a436fa42b03c334c1a628651e0d05a1d223de595b.png "nik2.png")

At each $i^{th}$ step, the tree becomes $4$ times bigger plus $2$ new nodes, as well as $5$ new edges connecting everything together. The length of the new edges being added at step $i$ is denoted by input $A_{i}$.

Calculate the sum of distances between each pair of nodes; as these answers may run large, print your answer modulo $1000000007$.

## Input Format

The first line contains an integer, $N$ (the number of steps). The second line contains $N$ space-separated integers describing $A_0$, $A_1, \ldots, A_{N-2}, A_{N-1}$.

**Constraints**  
$1\le N \le 10^6$  
$1 \le A_i \le 9$

**Subtask**   
For $50\%$ score $1 \le N\le 10$

## Output Format

Print the sum of distances between each pair of nodes [modulo](https://en.wikipedia.org/wiki/Modulo_operation) $1000000007$.

**Sample Input 0**

```
1
1
```

**Sample Output 0**

```
29
```

**Sample Input 1**

```
2
2 1
```

**Sample Output 1**

```
2641
```

## Explanation

**Sample 0**  
In this example, our tree looks like this:

![](images/c8385b699617c89b497ca290bc06427216554a821b3e68e2b60ec5b2cbf19207.png "nik4.png")

Let [formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem) denote the distance between nodes [formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem).

[formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem)
[formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem)
[formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem)
[formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem).

We print the result of [formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem) as our answer.

**Sample 1**

In this example, our tree looks like this:
![](images/355743bf1bb3bdc37abcecef3cf1a43d2285e4f4ce3ec33b6c9d5b556c769f1e.png "nik city2.png")

We calculate and sum the distances between nodes in the same manner as *Sample 0* above, and print the result of our [formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem), which is [formula on the original problem](https://www.hackerrank.com/challenges/hr-city/problem).
