# Cross Matrix

[Original problem](https://www.hackerrank.com/challenges/cross-matrix)

- **Difficulty:** Medium

You are given a *N* \* *N* matrix, *U*. You have to choose 2 sub-matrices A and B made of only 1s of *U*, such that, they have at least 1 cell in common, and each matrix is not completely engulfed by the other, i.e.,

If *U* is of the form

![image-U](images/ed467241fc0109ebbcf9b325f560c1ea535ffdb995c23e71c4bca942edcf9cfb.png)

and *A* is of the form

![image-A](images/751b9e708b3ff345c6d7aa5397695c79141b4803f9a9b891c0441186643a993c.png)

and *B* is of the form

![image-B](images/8749155f1db0bf664926b877bd6010644771f4c89bf8b9b2f7bc89e41e87debb.png)

then, there exists atleast 1 a<sub>i, j</sub> : a<sub>i, j</sub> ∈ *A* and a<sub>i,j</sub> ∈ *B*   
then, there exists atleast 1 a<sub>i1, j1</sub> : a<sub>i1, j1</sub> ∈ *A* and a<sub>i1,j1</sub> ∉ *B*   
then, there exists atleast 1 a<sub>i2, j2</sub> : a<sub>i2, j2</sub> ∈ *B* and a<sub>i2,j2</sub> ∉ *A*   
a<sub>x,y</sub> = 1 ∀ a<sub>x,y</sub> ∈ *A*   
a<sub>x,y</sub> = 1 ∀ a<sub>x,y</sub> ∈ *B*

How many such (*A*, *B*) exist?

**Input Format**   
The first line of the input contains a number *N*.   
*N* lines follow, each line containing *N* integers (0/1) **NOT** separated by any space.

**Output Format**   
Output the total number of such (A, B) pairs. If the answer is greater than or equal to 10<sup>9</sup> + 7,
then print answer modulo (%) 10<sup>9</sup> + 7.

**Constraints**

2 ≤ *N* ≤ 1500   
a<sub>i,j</sub> ∈ [0, 1] : 0 ≤ i, j ≤ N - 1

**Sample Input**

```
4
0010
0001
1010
1110
```

**Sample Output**

```
10
```

**Explanation**

X means the common part of A and B.   
We can swap A and B to get another answer.

```
0010
0001
A010
XB10

0010
0001
A010
XBB0

0010
0001
10A0
1BX0

0010
0001
10A0
BBX0

0010
0001
1010
AXB0
```

**TimeLimits**

Time limit for this challenge is mentioned [here](http://hr-testcases.s3.amazonaws.com/2492/timelimit.json)
