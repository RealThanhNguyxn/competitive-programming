# Placements

[Original problem](https://www.hackerrank.com/challenges/placements)

- **Difficulty:** Medium

You are given three tables: *Students*, *Friends* and *Packages.* *Students* contains two columns: *ID* and *Name*. *Friends* contains two columns: *ID* and *Friend\_ID* (*ID* of the ONLY best friend). *Packages* contains two columns: *ID* and *Salary* (offered salary in $ thousands per month).

![](images/b41154c01e218f6bab36214a2dbaad56f03c763c168d9c6bf3ad7d14a97ea3de.png)

Write a query to output the names of those students whose best friends got offered a higher salary than them. Names must be ordered by the salary amount offered to the best friends. It is guaranteed that no two students got same salary offer.

**Sample Input**

![](images/0870ec49a7c02f641057fac959e9d912cf5b940ab2a4ef5b507cde09fd44d8fb.png)
![](images/c23045e60708081b437cb0ffd08d4c2ba267db374bfc3c9bf6131a17ebe6ff2b.png)

**Sample Output**

```
Samantha
Julia
Scarlet
```

**Explanation**

See the following table:

![](images/1630981cfd89cb213f4d7b635000702f648173c7b5e1701bf69cc5f6bbae7864.png)

Now,

* *Samantha's* best friend got offered a higher salary than her at 11.55
* *Julia's* best friend got offered a higher salary than her at 12.12
* *Scarlet's* best friend got offered a higher salary than her at 15.2
* *Ashley's* best friend did NOT get offered a higher salary than her

The name output, when ordered by the salary offered to their friends, will be:

* *Samantha*
* *Julia*
* *Scarlet*
