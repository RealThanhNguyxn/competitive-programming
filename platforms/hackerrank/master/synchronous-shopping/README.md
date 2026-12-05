# Synchronous Shopping

[Original problem](https://www.hackerrank.com/challenges/synchronous-shopping)

- **Difficulty:** Medium

Bitville is a seaside city that has a number of shopping centers connected by bidirectional roads, each of which has a travel time associated with it. Each of the shopping centers may have a fishmonger who sells one or more kinds of fish. Two cats, *Big Cat* and *Little Cat*, are at shopping center [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) (each of the centers is numbered consecutively from [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem)). They have a list of fish they want to purchase, and to save time, they will divide the list between them. Determine the total travel time for the cats to purchase all of the types of fish, finally meeting at shopping center [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem). Their paths may intersect, they may backtrack through shopping center [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem), and one may arrive at a different time than the other. The minimum time to determine is when both have arrived at the destination.

For example, there are [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) shopping centers selling [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) types of fish. The following is a graph that shows a possible layout of the shopping centers connected by [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) paths. Each of the centers is labeled [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem). Here [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) represent *Big Cat* and *Little Cat*, respectively. In this example, both cats take the same path, i.e. [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) and arrive at time [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) having purchased all three types of fish they want. Neither cat visits shopping centers [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) or [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem).

![image](images/0a1cbfc6712bad092ae84d8cbf0da38e3dc04e2fe94ceb192b2c1b28cf880e8d.png)

**Function Description**

Complete the *shop* function in the editor below. It should return an integer that represents the minimum time required for their shopping.

shop has the following parameters:   
- *n*: an integer, the number of shopping centers   
- *k*: an integer, the number of types of fish   
- *centers*: an array of strings of space-separated integers where the first integer of each element is the number of types of fish sold at a center and the remainder are the types sold   
- *roads*: a 2-dimensional array of integers where the first two values are the shopping centers connected by the bi-directional road, and the third is the travel time for that road

## Input Format

The first line contains $3$ space-separated integers: $n$ (the number of shopping centers), $m$ (the number of roads), and $k$ (the number of types of fish sold in Bitville), respectively.

Each line $i$ of the $n$ subsequent lines ($1 \le i \le n$) describes a shopping center as a line of space-separated integers. Each line takes the following form:

* The first integer, $t[i]$, denotes the number of types of fish that are sold by the fishmonger at the $i^{th}$ shopping center.
* Each of the $t[i]$ subsequent integers on the line describes a type of fish sold by that fishmonger, denoted by $A[i][z]$, where $1 \leq z \leq t[i]$ going forward.

Each line $j$ of the $m$ subsequent lines ($1 \le j \le m$) contains $3$ space-separated integers that describe a road. The first two integers, $u[j]$ and $v[j]$, describe the two shopping centers it connects. The third integer, $w[j]$, denotes the amount of time it takes to travel the road.

## Constraints

* $2 \leq n \leq 10^3$
* $1 \leq m \leq 2 \times 10^3$
* $1 \leq k \leq 10$
* $0 \leq t[i] \leq k$
* $1 \leq A[i][z] \leq k$
* All $A[i][z]$ are different for every fixed $i$.
* $1 \leq u[j], v[j] \leq N$
* $1 \leq w[j] \leq 10^4$
* Each road connectes $2$ distinct shopping centers (i.e., no road connects a shopping center to itself).
* Each pair of shopping centers is directly connected by no more than $1$ road.
* It is possible to get to any shopping center from any other shopping center.
* Each type of fish is always sold by at least one fishmonger.

## Output Format

Print the minimum amount of time it will take for the cats to collectively purchase all $k$ fish and meet up at shopping center $n$.

## Sample Input

```
5 5 5
1 1
1 2
1 3
1 4
1 5
1 2 10
1 3 10
2 4 10
3 5 10
4 5 10
```

## Sample Output

```
30
```

## Explanation

![image](images/270e22e018deac88f270f75ffd2a0ea03752c7ee69009de13740d62daa62b15c.png)   
[formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) represents a location *Big Cat* visits, [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) represents a location where *Little Cat* visits.

*Big Cat* can travel [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) and buy fish at all of the shopping centers on his way.

*Little Cat* can then travel [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem), and buy fish from the fishmonger at the [formula on the original problem](https://www.hackerrank.com/challenges/synchronous-shopping/problem) shopping center only.
