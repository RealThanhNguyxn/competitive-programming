# Extremum Permutations

[Original problem](https://www.hackerrank.com/challenges/extremum-permutations)

- **Difficulty:** Medium

Let's consider a permutation *P = {p<sub>1</sub>, p<sub>2</sub>, ..., p<sub>N</sub>}* of the set of *N = {1, 2, 3, ..., N}* elements .

*P* is called a magic set if it satisfies both of the following constraints:

* Given a set of *K* integers, the elements in positions *a<sub>1</sub>, a<sub>2</sub>, ..., a<sub>K</sub>* are less than their adjacent elements, i.e., *p<sub>a<sub>i</sub>-1</sub> > p<sub>a<sub>i</sub></sub> < p<sub>a<sub>i</sub>+1</sub>*
* Given a set of *L* integers, elements in positions *b<sub>1</sub>, b<sub>2</sub>, ..., b<sub>L</sub>* are greater than their adjacent elements, i.e., *p<sub>b<sub>i</sub>-1</sub> < p<sub>b<sub>i</sub></sub> > p<sub>b<sub>i</sub>+1</sub>*

How many such magic sets are there?

**Input Format**   
The first line of input contains three integers *N*, *K*, *L* separated by a single space.   
The second line contains *K* integers, *a<sub>1</sub>, a<sub>2</sub>, ... a<sub>K</sub>* each separated by single space.   
the third line contains *L* integers, *b<sub>1</sub>, b<sub>2</sub>, ... b<sub>L</sub>* each separated by single space.

**Output Format**   
Output the answer modulo 1000000007 (10<sup>9</sup>+7).

**Constraints**   
3 <= *N* <= 5000   
1 <= K, L <= 5000   
2 <= a<sub>i</sub>, b<sub>j</sub> <= N-1, where i ∈ [1, K] AND j ∈ [1, L]

**Sample Input #00**

```
4 1 1
2
3
```

**Sample Output #00**

```
5
```

**Explanation #00**

Here, N = 4 a<sub>1</sub> = 2 and b<sub>1</sub> = 3. The 5 permutations of {1,2,3,4} that satisfy the condition are

* 2 1 4 3
* 3 2 4 1
* 4 2 3 1
* 3 1 4 2
* 4 1 3 2

**Sample Input #01**

```
10 2 2
2 4
3 9
```

**Sample Output #01**

```
161280
```
