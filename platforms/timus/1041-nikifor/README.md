# Nikifor

[Original problem](https://acm.timus.ru/problem.aspx?space=1&num=1041)

- **Limits:** Time limit: 1.0 second Memory limit: 64 MB

Nikifor has decided to present the dean of the Department of Mathematics and Mechanics with a linearly independent vector system (you know, that we’ve just celebrated jubilees of the University and of the Department). A store sells *M* items of *N*-dimensional vectors. For *i*-th vector its price *c<sub>i</sub>* is known. Nikifor wants to buy *N* linearly independent vectors paying for them minimal sum of money.

Write a program that would determine which vectors Nikifor should buy or would inform that it is impossible to satisfy his requirements.

### Input

The first line contains integers *M* and *N* (3 ≤ *N* ≤ 50; *N* ≤ *M* ≤ 2000). The next *M* lines contain the vectors on sale. All of the coordinates are integers with an absolute value not exceeding 2000. The next *M* lines contain prices *c<sub>i</sub>*, one number in each line. The prices are positive integers not exceeding 15 000.

### Output

In the first line output the minimal amount of money that Nikifor is to pay or the number 0, if Nikifor’s requirements cannot be satisfied in this store. If it is possible to make a purchase, then the next *N* lines should contain the numbers of the vectors that Nikifor should buy. If several sets of such numbers are possible, you should write one of them which is minimal according to the lexicographic order.

### Sample

#### Input

```
5 3
1 0 0
0 1 0
0 0 1
0 0 2
0 0 3
10
20
30
10
10
```

#### Output

```
40
1 
2 
4
```

**Problem Author:** Dmitry Filimonenkov   
**Problem Source:** Ural State University Internal Contest October'2000 Students Session
