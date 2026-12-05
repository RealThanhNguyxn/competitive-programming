# Real Estate Broker

[Original problem](https://www.hackerrank.com/challenges/real-estate-broker)

- **Difficulty:** Hard

You are a real estate broker in ancient Knossos. You have $m$ unsold houses, and each house $j$ has an area, $x_j$, and a minimum price, $y_j$. You also have $n$ clients, and each client $i$ wants a house with an area greater than $a_i$ and a price less than or equal to $p_i$.

Each client can buy *at most* one house, and each house can have *at most* one owner. What is the maximum number of houses you can sell?

## Input Format

The first line contains two space-separated integers describing the respective values of $n$ (the number of clients) and $m$ (the number of houses).   
Each line $i$ of the $n$ subsequent lines contains two space-separated integers describing the respective values of $a_i$ and $p_i$ for client $i$.   
Each line $j$ of the $m$ subsequent lines contains two space-separated integers describing the respective values of $x_j$ and $y_j$ for house $j$.

## Constraints

* $1 \le n,m \le 1000$
* $1 \le a_i, p_i \le 10^9$, where $0 \le i \lt n$.
* $1 \le x_j, y_j \le 10^9$, where $0 \le j \lt m$.

## Output Format

Print a single integer denoting the maximum number of houses you can sell.

## Sample Input 0

```
3 3
5 110
9 500
20 400
10 100
2 200
30 300
```

## Sample Output 0

```
2
```

## Explanation 0

Recall that each client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) is only interested in some house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) where [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem). The diagram below depicts which clients will be interested in which houses:

![image](images/40e137d4af920d5dd093079a4c85fdee307d8a2bb23185b2a124abbda8359648.png)

* Client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) will be interested in house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) because it has more than [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) units of space and costs less than [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem). Both of the other houses are outside of this client's price range.
* Client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) will be interested in houses [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem), as both these houses have more than [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) units of space and cost less than [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem). They will not be interested in the remaining house because it's too small.
* Client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) will be interested in house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) because it has more than [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) units of space and costs less than [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem). They will not be interested in the other two houses because they are too small.

All three clients are interested in the same two houses, so you can sell *at most* two houses in the following scenarios:

* Client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) buys house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) and client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) buys house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem).
* Client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) buys house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) and client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) buys house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem).
* Client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) buys house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) and client [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem) buys house [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem).

Thus, we print the maximum number of houses you can sell, [formula on the original problem](https://www.hackerrank.com/challenges/real-estate-broker/problem), on a new line.
