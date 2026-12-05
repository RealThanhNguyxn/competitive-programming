# Students Marks Sum

[Original problem](https://www.hackerrank.com/challenges/students-marks-sum)

- **Difficulty:** Easy

You are given an array of integers, $marks$, denoting the marks scored by students in a class.

* The alternating elements $marks_{0}$, $marks_{2}$, $marks_{4}$ and so on denote the marks of boys.
* Similarly, $marks_{1}$, $marks_{3}$, $marks_{5}$ and so on denote the marks of girls.

The array name, $marks$, works as a pointer which stores the base address of that array. In other words, $marks$ contains the address where $marks_{0}$ is stored in the memory.

For example, let $marks = [3, 2, 5]$ and $marks$ stores *0x7fff9575c05f*. Then, *0x7fff9575c05f* is the memory address of $marks_{0}$.

![image](images/de47c2b4d6217480d1e0d4b2d9c3fff66299bc3d0d8bac6d30d908df8886e887.png)

**Function Description**

Complete the function, *marks\_summation* in the editor below.

*marks\_summation* has the following parameters:

* *int marks[number\_of\_students]:* the marks for each student
* *int number\_of\_students:* the size of marks[]
* *char gender:* either 'g' or 'b'

**Returns**

* *int:* the sum of marks for boys if $gender = b$, or of marks of girls if $gender = g$

## Input Format

* The first line contains $number\_of\_students$, denoting the number of students in the class, hence the number of elements in $marks$.
* Each of the $number\_of\_students$ subsequent lines contains $marks_{i}$.
* The next line contains $gender$.

## Constraints

* $1 \le number\_of\_students \le 10^3$
* $1 \le marks_{i} \le 10^3$ (where $0 \le i < number\_of\_students$)
* $gender$ = $g$ or $b$

## Sample Input 0

```
3
3
2
5
b
```

## Sample Output 0

```
8
```

## Explanation 0

[formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [3, 2, 5] and [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem).

So, [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem).

## Sample Input 1

```
5
1
2
3
4
5
g
```

## Sample Output 1

```
6
```

## Explanation 1

[formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [1, 2, 3, 4, 5] and [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem)

So, [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem)
= [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem)
= [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem).

## Sample Input 2

```
1
5
g
```

## Sample Output 2

```
0
```

## Explanation 2

[formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [5] and [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem)

Here, [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) does not exist. So, [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/students-marks-sum/problem).
