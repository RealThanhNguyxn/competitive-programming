# Contest Leaderboard

[Original problem](https://www.hackerrank.com/challenges/contest-leaderboard)

- **Difficulty:** Medium

You did such a great job helping Julia with her last coding contest challenge that she wants you to work on this one, too!

The total score of a hacker is the sum of their maximum scores for all of the challenges. Write a query to print the *hacker\_id*, *name*, and total score of the hackers ordered by the descending score. If more than one hacker achieved the same total score, then sort the result by ascending *hacker\_id*. Exclude all hackers with a total score of $0$ from your result.

## Input Format

The following tables contain contest data:

* *Hackers:* The *hacker\_id* is the id of the hacker, and *name* is the name of the hacker. ![](images/7ddb38d27d3dd6e04a1b9bf4514ab68812d12266b0dd3243f506493b15b67aee.png)
* *Submissions:* The *submission\_id* is the id of the submission, *hacker\_id* is the id of the hacker who made the submission, *challenge\_id* is the id of the challenge for which the submission belongs to, and *score* is the score of the submission. ![](images/3e94c5700ab0b26807d15ecf01d010fe11c1b1a3691e1506e6fe949ba963a0fd.png)

## Sample Input

*Hackers* Table: ![](images/fe7c8954cde8f972a01df238aa20af9387b8ce5d0318edcf6691e737d823f96e.png)

*Submissions* Table: ![](images/f02ca66ee8a3ec8a5c7346934d577c8557aaa99eda985a7ef37a1b92344b14a2.png)

## Sample Output

```
4071 Rose 191
74842 Lisa 174
84072 Bonnie 100
4806 Angela 89
26071 Frank 85
80305 Kimberly 67
49438 Patrick 43
```

## Explanation

Hacker *4071* submitted solutions for challenges *19797* and *49593*, so the total score [formula on the original problem](https://www.hackerrank.com/challenges/contest-leaderboard/problem).

Hacker *74842* submitted solutions for challenges *19797* and *63132*, so the total score [formula on the original problem](https://www.hackerrank.com/challenges/contest-leaderboard/problem)

Hacker *84072* submitted solutions for challenges *49593* and *63132*, so the total score [formula on the original problem](https://www.hackerrank.com/challenges/contest-leaderboard/problem).

The total scores for hackers *4806*, *26071*, *80305*, and *49438* can be similarly calculated.
