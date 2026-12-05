# Higher Than 75 Marks

[Original problem](https://www.hackerrank.com/challenges/more-than-75-marks)

- **Difficulty:** Easy

Query the *Name* of any student in **STUDENTS** who scored higher than $75$ *Marks*. Order your output by the *last three characters* of each name. If two or more students both have names ending in the same last three characters (i.e.: Bobby, Robby, etc.), secondary sort them by ascending *ID*.

## Input Format

The **STUDENTS** table is described as follows:
![](images/740e933bf051ed19ab5e06d2f7b27d1aa171918954f8ecc196c82789ce00ad9f.png)
The *Name* column only contains uppercase (`A`-`Z`) and lowercase (`a`-`z`) letters.

## Sample Input

![](images/a17b9c4203f503c91682c56afe8e760fd22a6521a16d94d673ef1a9e246f3dc0.png)

## Sample Output

```
Ashley
Julia
Belvet
```

## Explanation

Only Ashley, Julia, and Belvet have *Marks* > [formula on the original problem](https://www.hackerrank.com/challenges/more-than-75-marks/problem). If you look at the last three characters of each of their names, there are no duplicates and 'ley' < 'lia' < 'vet'.
