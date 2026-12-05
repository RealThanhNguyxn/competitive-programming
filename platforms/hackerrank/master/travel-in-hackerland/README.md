# Travel in HackerLand

[Original problem](https://www.hackerrank.com/challenges/travel-in-hackerland)

- **Difficulty:** Hard

HackerLand is a country with $n$ beautiful cities and $m$ undirected roads. Like every other beautiful country, HackerLand has traffic jams.

Each road has a *crowd value*. The crowd value of a path is defined as the maximum crowd value for all roads in the path. For example, if the crowd values for all roads are $[1, 4, 5, 6, 3]$, then the crowd value for the path will be $max(1, 4, 5, 6, 3) = 6$.

Each city $i$ has a type value, $T_i$, denoting the type of buildings in the city.

David just started his vacation in HackerLand. He wants to travel from city $x$ to city $y$. He also wants to see at least $k$ different types of buildings along the path from $x$ to $y$. When choosing a path from city $x$ to city $y$ that has at least $k$ different types of buildings along the path, David always selects the one with the *minimum* crowd value.

You will be given $q$ queries. Each query takes the form of $3$ space-separated integers, $x_i$, $y_i$, and $k_i$, denoting the respective values for starting city, destination city, and minimum number of unique buildings that David wants to see along the way. For each query, you must print the minimum crowd value for a path between $x_i$ and $y_i$ that has at least $k_i$ different buildings along the route. If there is no such path, print `-1`.

**Note:** A path may contain cycles (i.e., the same roads or cities may be traveled more than once).

## Input Format

The first line contains $3$ space-separated integers denoting the respective values for $n$ (the number of cities), $m$ (the number of roads), and $q$ (the number of queries).
  
  
The second line contains $n$ space-separated integers describing the respective building type for each city in array $T$ (where the $i$-th value is $T_i$ and $1 \leq i \leq n$).   
   
Each of the $m$ subsequent lines defines a road in the form of $3$ space-separated integers, $x_i$, $y_i$, and $u_i$, defining an undirected road with crowd value $u_i$ that connects cities $x_i$ and $y_i$.   
  
Each of the $q$ subsequent lines defines a query in the form of $3$ space-separated integers, $x_j$, $y_j$, and $k_j$ (where $0 \le j \lt q$), respectively.

## Constraints

* $1 \le n, m, q \le 10^5$
* $1 \le T_i, u_i \le 10^9$
* $1 \le x_j, y_j, k_j \le n$
* Each road connect $2$ distinct cities, meaning no road starts and ends in the same city.

## Output Format

For each query, print its answer on a new line.

## Sample Input

```
7 6 1
1 1 4 5 1 3 2
1 2 3
2 6 2
2 3 4
3 4 3
2 4 9
5 7 9
1 2 4
```

## Sample Output

```
4
```

## Explanation

The diagram below depicts the country given as *Sample Input*. Different values of [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem) are shown in different colors.

![](images/286471014256bfdd4289f3342622f2f5806e2c632eda6659ba2d86911a04918f.png "davaro.png")

The path for the last query (`1 2 4`) will be [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem). David sees his first type of building in cities [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem), his second type of building in city [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem), his third type of building in city [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem), and his fourth type of building in city [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem). The crowd values for each road traveled on this path are [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem); the maximum of these values is [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem). Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/travel-in-hackerland/problem) on a new line.
