# A or B

[Original problem](https://www.hackerrank.com/challenges/aorb)

- **Difficulty:** Medium

Consider four numbers: $A$, $B$, $C$, and $K$. You must change *at most* $K$ bits in $A$ and $B$ to form the numbers $A'$ and $B'$ satisfying the equation $A'\ |\ B'  = C$. Here, the | symbol denotes the *bitwise OR* operation.

Given $Q$ sets of the numbers defined above, find and print the respective values of $A'$ and $B'$ on new lines; if no such value exists, print $-1$ instead. If there are multiple solutions, make $A'$ as small as possible; if there are still multiple solutions, make $B'$ as small as possible.

**Notes:**

* $A$, $B$, and $C$ are given in [Hexadecimal (base 16)](https://en.wikipedia.org/wiki/Hexadecimal), and $K$ is given in decimal (base 10).
* If the number of bits changed in $A$ is $k_{a}$ and the number of bits changed in B is $k_{b}$, then $k_{a}+k_{b}$ must be $\le K$.

## Input Format

The first line contains an integer, $Q$, denoting the number of queries. The subsequent lines describe each respective query as follows:

* The first line contains a single integer denoting the value of $K$.
* Each of the next $3$ lines contains a [Hexadecimal (base 16)](https://en.wikipedia.org/wiki/Hexadecimal) number describing the respective values of $A$, $B$, and $C$.

## Constraints

* $1 \le Q \le 5$
* $0 \le K \le 5 \times 10^5$
* $0 \lt A, B, C \lt 16^{5 \times 10^4}$

## Output Format

Print two lines of output for each query:

1. The first line should contain a [Hexadecimal (base 16)](https://en.wikipedia.org/wiki/Hexadecimal) number denoting the value of $A'$.
2. The second line must contain a [Hexadecimal (base 16)](https://en.wikipedia.org/wiki/Hexadecimal) number denoting the value of $B'$.

If no valid answer exists, you must instead print one line of output with the integer $-1$.

**Note**: The letters in Hexadecimal numbers must be in uppercase.

## Sample Input

```
3
8
2B
9F
58
5
B9
40
5A
2
91
BE
A8
```

## Sample Output

```
8
58
18
42
-1
```

## Explanation

*Query 0:*   
In this query, [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem).   
Change [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem). [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) bits are changed.

![](images/f143e96291a0fdb25c4afe84f5891f1394bf839aa4ac22d63e6c4662117b9532.png "aorb(1).png")

Change B = [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem). [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) bits are changed.

![](images/5cf447d3e1340f8d3c00f951ebafee5d0a4b5f5a167653e28b7338bed0ab396a.png "aorb(2).png")

[formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem)

*Query 1:*   
In this query, [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem).   
Change [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem). [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) bits are changed.   
Change [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem). Only [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem) bit is changed.

[formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem)

*Query 2:*   
There is no valid answer, so we print [formula on the original problem](https://www.hackerrank.com/challenges/aorb/problem).
