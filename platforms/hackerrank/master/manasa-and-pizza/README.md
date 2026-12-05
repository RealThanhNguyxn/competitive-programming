# Manasa and Pizza

[Original problem](https://www.hackerrank.com/challenges/manasa-and-pizza)

- **Difficulty:** Medium

With the college fest approaching soon, Manasa is following a strict dieting regime . Today, she just cannot resist her temptation for having a pizza. An inner conflict ensues, and she decides that she will have a pizza, only if she comes up with a solution to the problem stated below. Help her get the pizza for herself.

Given a list *L* of *N* numbers, where   
*L = { a<sub>1</sub>, a<sub>2</sub>, a<sub>3</sub>, a<sub>4</sub> .... , a<sub>N</sub>}*   
Find the value of *M* that is computed as described below.

![im1](images/ba14b931ce1bbf511e08d25b61358c4bf49281f9a670eb6c6e52c0e7de3ae1bb.jpg)

**Input Format**   
The first line contains an integer *N* i.e. size of the list *L*.   
The next line contains *N* space separated integers, each representing an element of the list *L*.

**Output Format**   
Print the value of *M* \_modulo (10<sup>9</sup> + 7)\_.

**Constraints**   
1 ≤ *N* ≤ 5100  
0 ≤ *a<sub>i</sub>* ≤ 10<sup>15</sup> , where *i ∈ [1 .. N]*

**Sample Input 00**

```
3
1 2 3
```

**Sample Output 00**

```
40392
```

**Explanation**

There are 8 subsets of given set,

1. S = {1,2,3} and L - S ={0} value of F(6) = 19601
2. S = {1,2} and L - S ={3} value of F(0) = 1
3. S = {1,3} and L - S ={2} value of F(2) = 17
4. S = {2,3} and L - S ={1} value of F(4) = 577
5. S = {1} and L - S ={2,3} value of F(4) = 577
6. S = {2} and L - S ={1,3} value of F(2) = 17
7. S = {3} and L - S ={1,2} value of F(0) = 1
8. S = {} and L - S ={1,2,3} value of F(6) = 19601

Adding all these values, we get M = 40392.
