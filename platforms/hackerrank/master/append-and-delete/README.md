# Append and Delete

[Original problem](https://www.hackerrank.com/challenges/append-and-delete)

- **Difficulty:** Easy

You have two strings of lowercase English letters. You can perform two types of operations on the first string:

1. *Append* a lowercase English letter to the end of the string.
2. *Delete* the last character of the string. Performing this operation on an empty string results in an empty string.

Given an integer, $k$, and two strings, $s$ and $t$, determine whether or not you can convert $s$ to $t$ by performing *exactly* $k$ of the above operations on $s$. If it's possible, print `Yes`. Otherwise, print `No`.

**Example**.
$s=[a,b,c]$   
$t=[d,e,f]$   
$k=6$

To convert $s$ to $t$, we first delete all of the characters in $3$ moves. Next we add each of the characters of $t$ in order. On the $6^{th}$ move, you will have the matching string. Return `Yes`.

If there were more moves available, they could have been eliminated by performing multiple deletions on an empty string. If there were fewer than $6$ moves, we would not have succeeded in creating the new string.

**Function Description**

Complete the *appendAndDelete* function in the editor below. It should return a string, either `Yes` or `No`.

appendAndDelete has the following parameter(s):

* *string s*: the initial string
* *string t*: the desired string
* *int k*: the exact number of operations that must be performed

**Returns**

* *string:* either `Yes` or `No`

## Input Format

The first line contains a string $s$, the initial string.   
The second line contains a string $t$, the desired final string.   
The third line contains an integer $k$, the number of operations.

## Constraints

* $1 \le |s| \le 100$
* $1 \le |t| \le 100$
* $1 \le k \le 100$
* $s$ and $t$ consist of lowercase English letters, $\text{ascii[a-z]}$.

## Sample Input 0

```
hackerhappy
hackerrank
9
```

## Sample Output 0

```
Yes
```

## Explanation 0

We perform [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) delete operations to reduce string [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) to `hacker`. Next, we perform [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) append operations (i.e., `r`, `a`, `n`, and `k`), to get `hackerrank`. Because we were able to convert [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) by performing exactly [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) operations, we return `Yes`.

## Sample Input 1

```
aba
aba
7
```

## Sample Output 1

```
Yes
```

## Explanation 1

We perform [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) delete operations to reduce string [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) to the empty string. Recall that though the string will be empty after [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) deletions, we can still perform a delete operation on an empty string to get the empty string. Next, we perform [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) append operations (i.e., `a`, `b`, and `a`). Because we were able to convert [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) by performing exactly [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) operations, we return `Yes`.

## Sample Input 2

```
ashley
ash
2
```

## Sample Output 2

```
No
```

## Explanation 2

To convert `ashley` to `ash` a minimum of [formula on the original problem](https://www.hackerrank.com/challenges/append-and-delete/problem) steps are needed. Hence we print `No` as answer.
