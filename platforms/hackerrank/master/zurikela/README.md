# Zurikela's Graph

[Original problem](https://www.hackerrank.com/challenges/zurikela)

- **Difficulty:** Hard

Zurikela is creating a graph with a special graph maker. At the begining, it is empty and has no nodes or edges. He can perform $3$ types of operations:

1. $A$ $x$: Create a set of $x$ new nodes and name it $set$-$K$.
2. $B$ $x$ $y$: Create edges between nodes of $set$-$x$ and $set$-$y$.
3. $C$ $x$: Create a set composed of nodes from $set$-$x$ and its directly and indirectly connected nodes, called $set$-$K$. Note that each node can only exist in one set, so other sets become empty.

The first $set$'s name will be $set$-$1$. In first and third operation $K$ is referring to the index of new set:

```
K = [index of last created set] + 1
```

Create the graph by completing the $Q$ operations specified during input. Then calculate the [maximum number of independent nodes](https://en.wikipedia.org/wiki/Independent_set_%28graph_theory%29) (i.e.:how many nodes in the final graph which don't have direct edge between them).

## Input Format

The first line contains $Q$.   
The $Q$ subsequent lines each contain an operation to be performed.

**Constraints**   
$1 \le Q \le 10^5$.  
For the first operation, $1 \le x \le 10^4$.   
For the second operation, $x<y$ and all $y$s are *distinct*.  
For the second and third operation, it's guaranteed that $set$-$x$ and $set$-$y$ exist.

## Output Format

Print maximum number of *independent nodes* in the final graph (i.e.: nodes which have no direct connection to one another).

## Sample Input

```
8
A 1
A 2
B 1 2
C 1
A 2
A 3
B 3 4
B 4 5
```

## Sample Output

```
5
```

## Explanation

There are [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem) operations.

After first operation[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):

![](images/ceddfbef1c4a5012f204c575c02986191fb2bfe0b1f3dcca9836b2f1ea9a830d.png "zurikela.png")

After second operation[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):

![](images/5fc792a41e6268b1dbeef2ad801f3134209da2fbf7634ffe4d1fb884d89ce957.png "zurikela2.png")

After third operation[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):

![](images/fd0a1c2207f1bebd67b5ee44ec977f9c08156e095208701d7e95cd6cb178b686.png "zurikela3.png")

After fourth operation[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):

![](images/cdb14e0339eb6afb42270813a325a5a94426e17e9df9054ec193db75cd7f87d0.png "zurikela4.png")

After fifth and sixth operation [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):

![](images/122581ace4cd45a91e4c2c152d241bb905ecc2cd8035df168a372573b621d95e.png "zurikela5.png")

After seventh operation[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):
![](images/81f33849b173f4483e38c66a5f57535020fd5f14217481211580cd0983e8cc81.png "zurikela7.png")

After eigth operation[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem):

![](images/5a8294760c38bdf65f0360ba7b840d3a2348718ead7710b411a25a7e46400d5b.png "zurikela9.png")

There are [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem) independent nodes in [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem)-[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem) independent nodes in [formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem)-[formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem), so we print their sum ([formula on the original problem](https://www.hackerrank.com/challenges/zurikela/problem)) as our answer.
