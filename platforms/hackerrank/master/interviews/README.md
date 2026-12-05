# Interviews

[Original problem](https://www.hackerrank.com/challenges/interviews)

- **Difficulty:** Hard

Samantha interviews many candidates from different colleges using coding challenges and contests. Write a query to print the *contest\_id*, *hacker\_id*, *name*, and the sums of *total\_submissions*, *total\_accepted\_submissions*, *total\_views*, and *total\_unique\_views* for each contest sorted by *contest\_id*. Exclude the contest from the result if all four sums are $0$.

**Note:** A specific contest can be used to screen candidates at more than one college, but each college only holds $1$ screening contest.

---

## Input Format

The following tables hold interview data:

* *Contests:* The *contest\_id* is the id of the contest, *hacker\_id* is the id of the hacker who created the contest, and *name* is the name of the hacker. ![](images/3c750c1b38835754100d1aac310c7b01dc2177ffa31243a482934a24617bb3b0.png)
* *Colleges:* The *college\_id* is the id of the college, and *contest\_id* is the id of the contest that Samantha used to screen the candidates. ![](images/3a664b64836aea428cf5bafe907e1593071e0faf061a1f9ccf487c85e2e145e6.png)
* *Challenges:* The *challenge\_id* is the id of the challenge that belongs to one of the contests whose contest\_id Samantha forgot, and *college\_id* is the id of the college where the challenge was given to candidates. ![](images/df07b47d9021d24bf4bd8f4c909ff8d58c251e1e6162896f277617beaad14252.png)
* *View\_Stats:* The *challenge\_id* is the id of the challenge, *total\_views* is the number of times the challenge was viewed by candidates, and *total\_unique\_views* is the number of times the challenge was viewed by unique candidates. ![](images/3699875057708306f6d14a3bf7253b752326f4aaa949993924e77f6fc684e414.png)
* *Submission\_Stats:* The *challenge\_id* is the id of the challenge, *total\_submissions* is the number of submissions for the challenge, and *total\_accepted\_submission* is the number of submissions that achieved full scores. ![](images/1d8ef29ae02e6d61199743b7909d49eb927d9dc892a363cad416cd196aa881c3.png)

---

## Sample Input

*Contests* Table: ![](images/c65ee69533f60f32175e528cf41d490f1ec6d17cbb9a0d8e819bf3b7ed066d0e.png)
*Colleges* Table: ![](images/55f5adf3553a6a70e0d6abde3a1f95153a6d831a0709af1bd68e4ee991c6951a.png)
*Challenges* Table: ![](images/a1ff3b87cb09ce07e6d1ed21d1c9db0615b720f472fee47a12ca0ffbe76113e5.png)
*View\_Stats* Table: ![](images/f2ea0797aeaf3a9784629eb76698b5b70dbc68dd7e3271f140360c41f3c4d99d.png)
*Submission\_Stats* Table: ![](images/e34fd7e66054610c40b210cce8e1226d84b627335515f2a294b35252449f7233.png)

## Sample Output

```
66406 17973 Rose 111 39 156 56
66556 79153 Angela 0 0 11 10
94828 80275 Frank 150 38 41 15
```

## Explanation

The contest [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem) is used in the college [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem). In this college [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem), challenges [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem) are asked, so from the *view* and *submission* stats:

* Sum of total submissions [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem)
* Sum of total accepted submissions [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem)
* Sum of total views [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem)
* Sum of total unique views [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem)

Similarly, we can find the sums for contests [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/interviews/problem).
