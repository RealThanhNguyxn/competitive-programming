# Red John is Back

[Original problem](https://www.hackerrank.com/challenges/red-john-is-back)

- **Difficulty:** Medium

Red John has committed another murder. This time, he doesn't leave a red smiley behind. Instead he leaves a puzzle for Patrick Jane to solve. He also texts Teresa Lisbon that if Patrick is successful, he will turn himself in. The puzzle begins as follows.

There is a wall of size *4xn* in the victim's house. The victim has an infinite supply of bricks of size *4x1* and *1x4* in her house. There is a hidden safe which can only be opened by a particular configuration of bricks. First we must calculate the total number of ways in which the bricks can be arranged so that the entire wall is covered. The following diagram shows how bricks might be arranged to cover walls where $1 \le n \le 4$:

![image](images/e6db56b53bf2972edd9478709c33f685e25d978be2a97244275c757022d5347f.png)

There is one more step to the puzzle. Call the number of possible arrangements $M$. Patrick must calculate the number of prime numbers $P$ in the inclusive range $0 - M$.

As an example, assume $n=3$. From the diagram above, we determine that there is only one configuration that will cover the wall properly. $1$ is not a prime number, so $P=0$.

A more complex example is $n=5$. The bricks can be oriented in $3$ total configurations that cover the wall. The two primes $2$ and $3$ are less than or equal to $3$, so $P=2$.

![image](images/25aff0b8b8a843a0323db546469506a884fae70051df28c8ed2852d052fd57a7.png)

**Function Description**

Complete the *redJohn* function in the editor below. It should return the number of primes determined, as an integer.

redJohn has the following parameter(s):

* *n*: an integer that denotes the length of the wall

## Input Format

The first line contains the integer $t$, the number of test cases.   
Each of the next $t$ lines contains an integer $n$, the length of the $4\times n$ wall.

## Constraints

* $1 \le t \le 20$
* $1 \le n \le 40$

## Output Format

Print the integer $P$ on a separate line for each test case.

## Sample Input

```
2
1
7
```

## Sample Output

```
0
3
```

## Explanation

For [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem), the brick can be laid in 1 format only: vertically.

The number of primes [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem).

For [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem), one of the ways in which we can lay the bricks is

![Red John](images/8ed7c9b838e5f036b15c533f8c9a4d58385ee57ca0e50c67e3b67dbfcebae504.png)

There are [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem) ways of arranging the bricks for [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem) and there are [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem) primes [formula on the original problem](https://www.hackerrank.com/challenges/red-john-is-back/problem).
