# Reverse Shuffle Merge

[Original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge)

- **Difficulty:** Advanced

Given a string, $A$, we define some operations on the string as follows:

> a. *$reverse(A)$* denotes the string obtained by reversing string $A$. Example: $\texttt{reverse("abc") = "cba"}$
>
> b. *$shuffle(A)$* denotes any string that's a permutation of string $A$. Example: $\texttt{shuffle("god") ∈  ['god', 'gdo', 'ogd', 'odg', 'dgo', 'dog']}$
>
> c. *$merge(A1,A2)$* denotes any string that's obtained by interspersing the two strings $A1$ & $A2$, maintaining the order of characters in both. For example, $\texttt{A1 = "abc"}$ & $\texttt{A2 = "def"}$, one possible result of $merge(A1,A2)$ could be $\texttt{"abcdef"}$, another could be $\texttt{"abdecf"}$, another could be $\texttt{"adbecf"}$ and so on.

Given a string $s$ such that $\texttt{s ∈ merge(reverse(A), shuffle(A))}$ for some string $A$, find the [lexicographically](http://en.wikipedia.org/wiki/Lexicographical_order) smallest $A$.

For example, $s = abab$. We can split it into two strings of $ab$. The reverse is $ba$ and we need to find a string to shuffle in to get $abab$. The middle two characters match our reverse string, leaving the $a$ and $b$ at the ends. Our shuffle string needs to be $ab$. Lexicographically $ab \lt ba$, so our answer is $ab$.

**Function Description**

Complete the *reverseShuffleMerge* function in the editor below. It must return the lexicographically smallest string fitting the criteria.

reverseShuffleMerge has the following parameter(s):

* *s*: a string

## Input Format

A single line containing the string $s$.

## Constraints

* $s$ contains only lower-case English letters, *ascii[a-z]*
* $1 \le |s| \le 10000$

## Output Format

Find and return the string which is the lexicographically smallest valid $A$.

## Sample Input 0

```
eggegg
```

## Sample Output 0

```
egg
```

## Explanation 0

Split "eggegg" into strings of like character counts: "egg", "egg"   
reverse("egg") = "gge"   
shuffle("egg") can be "egg"   
"eggegg" belongs to the merge of ("gge", "egg")

The merge is: **[formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)gge[formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)**.

'egg' < 'gge'

## Sample Input 1

```
abcdefgabcdefg
```

## Sample Output 1

```
agfedcb
```

## Explanation 1

Split the string into two strings with like characters: [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem).   
Reverse [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)   
Shuffle [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem) can be [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)   
Merge to **[formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)bcdefga[formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)**

## Sample Input 2

```
aeiouuoiea
```

## Sample Output 2

```
aeiou
```

## Explanation 2

Split the string into groups of like characters: [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)   
Reverse [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)   
These merge to **[formula on the original problem](https://www.hackerrank.com/challenges/reverse-shuffle-merge/problem)uoiea**
