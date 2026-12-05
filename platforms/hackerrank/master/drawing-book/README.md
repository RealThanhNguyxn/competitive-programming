# Drawing Book

[Original problem](https://www.hackerrank.com/challenges/drawing-book)

- **Difficulty:** Easy

A teacher asks the class to open their books to a page number. A student can either start turning pages from the front of the book or from the back of the book. They always turn pages one at a time. When they open the book, page $1$ is always on the right side:

![image](images/c0157a8351b2f116d304fcff5b07b57ebba63e4852361892eeb96b7ded970e98.png)

When they flip page $1$, they see pages $2$ and $3$. Each page except the last page will always be printed on both sides. The last page may only be printed on the front, given the length of the book. If the book is $n$ pages long, and a student wants to turn to page $p$, what is the minimum number of pages to turn? They can start at the beginning or the end of the book.

Given $n$ and $p$, find and print the minimum number of pages that must be turned in order to arrive at page $p$.

**Example**

$n = 5$   
$p = 3$

![Untitled Diagram(4).png](images/e1d1cfd331f8c2826bafaa1fd8fbd22b15107c9d3ce7d310ed43b98ba37b1b6b.png)

Using the diagram above, if the student wants to get to page $3$, they open the book to page $1$, flip $1$ page and they are on the correct page. If they open the book to the last page, page $5$, they turn $1$ page and are at the correct page. Return $1$.

**Function Description**

Complete the *pageCount* function in the editor below.

pageCount has the following parameter(s):

* *int n*: the number of pages in the book
* *int p*: the page number to turn to

**Returns**

* *int:* the minimum number of pages to turn

## Input Format

The first line contains an integer $n$, the number of pages in the book.   
The second line contains an integer, $p$, the page to turn to.

## Constraints

* $1 \le n \le 10^5$
* $1 \le p \le n$

## Sample Input 0

```
6
2
```

## Sample Output 0

```
1
```

## Explanation 0

If the student starts turning from page [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem), they only need to turn [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem) page:

![Untitled Diagram(6).png](images/f031a0686268627e2710ac9e192f526e655327fe187e6860bbb80f4295335f68.png)

If a student starts turning from page [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem), they need to turn [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem) pages:

![Untitled Diagram(3).png](images/13d4d2acd3e274264702d42090e8135e8b5346d07f54db7668888a64abb0fde5.png)

Return the minimum value, [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem).

## Sample Input 1

```
5
4
```

## Sample Output 1

```
0
```

## Explanation 1

If the student starts turning from page [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem), they need to turn [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem) pages:

![Untitled Diagram(4).png](images/e1d1cfd331f8c2826bafaa1fd8fbd22b15107c9d3ce7d310ed43b98ba37b1b6b.png)

If they start turning from page [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem), they do not need to turn any pages:

![Untitled Diagram(5).png](images/0b0138bafd93d32be1e0b0917166e9a1630b476e56142682d89f8c01f02fbaa6.png)

Return the minimum value, [formula on the original problem](https://www.hackerrank.com/challenges/drawing-book/problem).
