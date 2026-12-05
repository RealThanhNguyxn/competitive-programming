# Roads and Libraries

[Original problem](https://www.hackerrank.com/challenges/torque-and-development)

- **Difficulty:** Medium

Determine the minimum cost to provide library access to all citizens of HackerLand. There are $n$ cities numbered from $1$ to $n$. Currently there are no libraries and the cities are not connected. Bidirectional roads may be built between any city pair listed in $cities$. A citizen has access to a library if:

* Their city contains a library.
* They can travel by road from their city to a city containing a library.

**Example**

The following figure is a sample map of HackerLand where the dotted lines denote possible roads:

![image](images/b3d1fe68cf95ed348c7cc6e1791bd3dedec66abf1b07c1dd8ccad95452abb613.png)

$c\_road = 2$   
$c\_lib = 3$   
$cities = [[1, 7], [1, 3], [1,2], [2, 3], [5, 6], [6, 8]]$

The cost of building any road is $c\_road = 2$, and the cost to build a library in any city is $c\_lib = 3$. Build $5$ roads at a cost of $5 \times 2 = 10$ and $2$ libraries for a cost of $6$. One of the available roads in the cycle $1 \rightarrow 2 \rightarrow 3 \rightarrow 1$ is not necessary.

There are $q$ queries, where each query consists of a map of HackerLand and value of $c\_lib$ and $c\_road$. For each query, find the minimum cost to make libraries accessible to all the citizens.

**Function Description**

Complete the function *roadsAndLibraries* in the editor below.   
roadsAndLibraries has the following parameters:

* *int n*: integer, the number of cities
* *int c\_lib*: integer, the cost to build a library
* *int c\_road*: integer, the cost to repair a road
* *int cities[m][2]*: each $cities[i]$ contains two integers that represent cities that can be connected by a new road

**Returns**   
- *int*: the minimal cost

## Input Format

The first line contains a single integer $q$, that denotes the number of queries.

The subsequent lines describe each query in the following format:   
- The first line contains four space-separated integers that describe the respective values of $n$, $m$, $c\_lib$ and $c\_road$, the number of cities, number of roads, cost of a library and cost of a road.   
- Each of the next $m$ lines contains two space-separated integers, $u[i]$ and $v[i]$, that describe a bidirectional road that can be built to connect cities $u[i]$ and $v[i]$.

## Constraints

* $1 \le q \le 10$
* $1 \le n \le 10^5$
* $0 \le m \le min(10^5, \large \frac{n \cdot (n-1)}{2})$
* $1 \le c\_road,c\_lib \le 10^5$
* $1 \le u[i], v[i] \le n$
* Each road connects two distinct cities.

## Sample Input

```
STDIN       Function
-----       --------
2           q = 2
3 3 2 1     n = 3, cities[] size m = 3, c_lib = 2, c_road = 1
1 2         cities = [[1, 2], [3, 1], [2, 3]]
3 1
2 3
6 6 2 5     n = 6, cities[] size m = 6, c_lib = 2, c_road = 5
1 3         cities = [[1, 3], [3, 4],...]
3 4
2 4
1 2
2 3
5 6
```

## Sample Output

```
4
12
```

## Explanation

Perform the following [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) queries:

1. HackerLand contains [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) cities and can be connected by [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) bidirectional roads. The price of building a library is [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) and the price for repairing a road is [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem).   
   ![image](images/b6d0ff8d014f3d51d6f859da6b187f51c0c1a17e5826f148886fb8c08c0c6559.png)

   The cheapest way to make libraries accessible to all is to:

   * Build a library in city [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) at a cost of [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem).
   * Build the road between cities [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) at a cost of [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem).
   * Build the road between cities [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) at a cost of [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem).

   This gives a total cost of [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem). Note that the road between cities [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) does not need to be built because each is connected to city [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem).
2. In this scenario it is optimal to build a library in each city because the cost to build a library is less than the cost to build a road.   
   ![image](images/0daa49fdf5aa74b17d660d845e079cb5d0592fcbf817bc1c4b5e3e5f959ba349.png)

   There are [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem) cities, so the total cost is [formula on the original problem](https://www.hackerrank.com/challenges/torque-and-development/problem).
