# Weighted Uniform Strings

[Original problem](https://www.hackerrank.com/challenges/weighted-uniform-string)

- **Difficulty:** Easy

A weighted string is a string of lowercase English letters where each letter has a *weight*. Character weights are $1$ to $26$ from $a$ to $z$ as shown below:

![image](images/6add1f523db3bfe77f1c786d978fe2a58aadd02e1e07f70588ff8cf87de6cb2a.png)

* The *weight of a string* is the sum of the weights of its characters. For example:

  ![image](images/cf40d833fe0f8cf68eaa3a4defaa4e555be22a3396aeccf075a4011ebc13c027.png)
* A *uniform string* consists of a single character repeated zero or more times. For example, `ccc` and `a` are uniform strings, but `bcb` and `cd` are not.

Given a string, $s$, let $U$ be the set of weights for all possible uniform contiguous [substrings](https://en.wikipedia.org/wiki/Substring) of string $s$. There will be $n$ queries to answer where each query consists of a single integer. Create a return array where for each query, the value is `Yes` if $query[i] \in U$. Otherwise, append `No`.

**Note:** The $\in$ symbol denotes that $x[i]$ is an [element of](https://en.wikipedia.org/wiki/Element_(mathematics)) set $U$.

**Example**   
$s = \text{'abbcccdddd'}$   
$queries = [1, 7, 5, 4, 15]$.

Working from left to right, weights that exist are:

```
string  weight
a       1
b       2
bb      4
c       3
cc      6
ccc     9
d       4
dd      8
ddd     12
dddd    16
```

Now for each value in $queries$, see if it exists in the possible string weights. The return array is `['Yes', 'No', 'No', 'Yes', 'No']`.

**Function Description**

Complete the *weightedUniformStrings* function in the editor below.

weightedUniformStrings has the following parameter(s):   
- *string s:* a string   
- *int queries[n]:* an array of integers

**Returns**   
- *string[n]:* an array of strings that answer the queries

## Input Format

The first line contains a string $s$, the original string.   
The second line contains an integer $n$, the number of queries.   
Each of the next $n$ lines contains an integer $queries[i]$, the weight of a uniform subtring of $s$ that may or may not exist.

## Constraints

* $1 \le length of s, n \le 10^5$
* $1 \le queries[i] \le 10^7$
* $s$ will only contain lowercase English letters, ascii[a-z].

## Sample Input 0

```
abccddde
6
1
3
12
5
9
10
```

## Sample Output 0

```
Yes
Yes
Yes
Yes
No
No
```

## Explanation 0

The weights of every possible *uniform substring* in the string `abccddde` are shown below:

![image](images/eea00c4e2a3e62318c8c9145479b16c04e4621df29177f1414795eedfb4e6584.png)

We print `Yes` on the first four lines because the first four queries match weights of uniform substrings of [formula on the original problem](https://www.hackerrank.com/challenges/weighted-uniform-string/problem). We print `No` for the last two queries because there are no uniform substrings in [formula on the original problem](https://www.hackerrank.com/challenges/weighted-uniform-string/problem) that have those weights.

Note that while `de` is a substring of [formula on the original problem](https://www.hackerrank.com/challenges/weighted-uniform-string/problem) that would have a weight of [formula on the original problem](https://www.hackerrank.com/challenges/weighted-uniform-string/problem), it is *not a uniform substring*.

Note that we are only dealing with contiguous substrings. So `ccc` is not a substring of the string `ccxxc`.

## Sample Input 1

```
aaabbbbcccddd
5
9
7
8
12
5
```

## Sample Output 1

```
Yes
No
Yes
Yes
No
```
