# Strange Counter

[Original problem](https://www.hackerrank.com/challenges/strange-code)

- **Difficulty:** Easy

There is a *strange counter*. At the first second, it displays the number $3$. Each second, the number displayed by decrements by $1$ until it reaches $1$. In next second, the timer resets to $2 \times \text{the initial number for the prior cycle}$ and continues counting down. The diagram below shows the counter values for each time $t$ in the first three cycles:

![](images/61938872ef7c398871429262e758df475c1f4889ed052c8df6678294c30fbb8d.png "strange(1).png")

Find and print the value displayed by the counter at time $t$.

**Function Description**

Complete the *strangeCounter* function in the editor below.

strangeCounter has the following parameter(s):

* *int t:* an integer

**Returns**

* *int:* the value displayed at time $t$

## Input Format

A single integer, the value of $t$.

## Constraints

* $1 \le t \le 10^{12}$

**Subtask**

* $1 \le t \le 10^{5}$ for $60 \%$ of the maximum score.

## Sample Input

```
4
```

## Sample Output

```
6
```

## Explanation

Time [formula on the original problem](https://www.hackerrank.com/challenges/strange-code/problem) marks the beginning of the second cycle. It is double the number displayed at the beginning of the first cycle:[formula on the original problem](https://www.hackerrank.com/challenges/strange-code/problem). This is shown in the diagram in the problem statement.
