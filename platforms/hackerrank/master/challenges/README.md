# Challenges

[Original problem](https://www.hackerrank.com/challenges/challenges)

- **Difficulty:** Medium

Julia asked her students to create some coding challenges.
Write a query to print the *hacker\_id*, *name*, and the total number of challenges created by each student. Sort your results by the total number of challenges in descending order. If more than one student created the same number of challenges, then sort the result by *hacker\_id*. If more than one student created the same number of challenges and the count is less than the maximum number of challenges created, then exclude those students from the result.

## Input Format

The following tables contain challenge data:

* *Hackers:* The *hacker\_id* is the id of the hacker, and *name* is the name of the hacker. ![](images/25f17d205401d9983ed2397dc2b27bb1bb237ff3277f57ca0715daa69399ddb1.png)
* *Challenges:* The *challenge\_id* is the id of the challenge, and *hacker\_id* is the id of the student who created the challenge. ![](images/886b40cb1afbce2117c6496ec572722e9476baa809a53b599f56669b0a422a40.png)

---

**Sample Input 0**

*Hackers* Table: ![](images/cbaca7545a3626ac194b346b94cad0cc8af263e8d7a1d6369b005ef65423ed20.png)
*Challenges* Table: ![](images/bb8ce0c9bdbbde263d98a8723a5f2131add0bb337873ec225d5aa83f31925f10.png)

**Sample Output 0**

```
21283 Angela 6
88255 Patrick 5
96196 Lisa 1
```

**Sample Input 1**

*Hackers* Table: ![](images/80a3da05d7998f435aadcd835c228e8c30a11bc7113127410800e426bd10f756.png)
*Challenges* Table: ![](images/ecbfc5a937f7d18466da221948a1624149bd93211ace5960dcd640973a4549fd.png)

**Sample Output 1**

```
12299 Rose 6
34856 Angela 6
79345 Frank 4
80491 Patrick 3
81041 Lisa 1
```

## Explanation

For *Sample Case 0*, we can get the following details:   
![](images/c9c24c1b1889c3c825d2744a7892351c042ddeca0d89aff123815f12c438b631.png)   
Students [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) both created [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) challenges, but the maximum number of challenges created is [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) so these students are excluded from the result.

For *Sample Case 1*, we can get the following details:   
![](images/0679bf5cce67811197d1c9a87420878c821a08d148224f495b416dd5ce91eb93.png)   
Students [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) both created [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) challenges. Because [formula on the original problem](https://www.hackerrank.com/challenges/challenges/problem) is the maximum number of challenges created, these students are included in the result.
