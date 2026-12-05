# Calculate the Nth term

[Original problem](https://www.hackerrank.com/challenges/recursion-in-c)

- **Difficulty:** Easy

**Objective**   
This challenge will help you learn the concept of recursion.

A function that calls itself is known as a recursive function. The C programming language supports recursion. But while using recursion, one needs to be careful to define an exit condition from the function, otherwise it will go into an infinite loop.

To prevent infinite recursion, $if...else$ statement (or similar approach) can be used where one branch makes the recursive call and other doesn't.

```
void recurse() {
    .....
    recurse()  //recursive call
    .....
}
int main() {
    .....
    recurse(); //function call
    .....
}
```

**Task**

There is a series, $S$, where the next term is the sum of pervious three terms. Given the first three terms of the series, $a$, $b$, and $c$ respectively, you have to output the *n<sup>th</sup>* term of the series using recursion.

Recursive method for calculating *n<sup>th</sup>* term is given below.

$$
S(n) = \begin{cases}a & n = 1,\\b & n = 2,\\c & n = 3,\\S(n-1) + S(n-2) + S(n-3) & otherwise\end{cases}
$$

## Input Format

* The first line contains a single integer, $n$.
* The next line contains *3* space-separated integers, $a$, $b$, and $c$.

## Constraints

* $1 \le n \le 20$
* $1 \le a, b, c \le 100$

## Output Format

Print the *n<sup>th</sup>* term of the series, $S(n)$.

## Sample Input 0

```
5
1 2 3
```

## Sample Output 0

```
11
```

## Explanation 0

Consider the following steps:

1. [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem)
2. [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem)
3. [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem)
4. [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem)
5. [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem)

From steps [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), we can say [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem); then using the values from step [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem), we get [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem). Thus, we print [formula on the original problem](https://www.hackerrank.com/challenges/recursion-in-c/problem) as our answer.
