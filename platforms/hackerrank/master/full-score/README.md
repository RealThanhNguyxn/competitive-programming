# Top Competitors

[Original problem](https://www.hackerrank.com/challenges/full-score)

- **Difficulty:** Medium

Julia just finished conducting a coding contest, and she needs your help assembling the leaderboard! Write a query to print the respective *hacker\_id* and *name* of hackers who achieved full scores for *more than one* challenge. Order your output in descending order by the total number of challenges in which the hacker earned a full score. If more than one hacker received full scores in same number of challenges, then sort them by ascending *hacker\_id*.

---

## Input Format

The following tables contain contest data:

* *Hackers:* The *hacker\_id* is the id of the hacker, and *name* is the name of the hacker. ![](images/9b03fa440ec0a1c241525a151914b4ef5fce628c52a2fcbccf41ff0952a7b9be.png)
* *Difficulty:* The *difficult\_level* is the level of difficulty of the challenge, and *score* is the maximum score that can be achieved for a challenge at that difficulty level. ![](images/81bfb578d77e2ec06c913ba7e4ae081c80e17dd442b0266c784bc78b31a74935.png)
* *Challenges:* The *challenge\_id* is the id of the challenge, the *hacker\_id* is the id of the hacker who created the challenge, and *difficulty\_level* is the level of difficulty of the challenge. ![](images/ff91dd3c5dda2725451c84869f09f79976d3b6ac3986173a27e31483072feded.png)
* *Submissions:* The *submission\_id* is the id of the submission, *hacker\_id* is the id of the hacker who made the submission, *challenge\_id* is the id of the challenge that the submission belongs to, and *score* is the score of the submission. ![](images/59b20ea9e79e5e828fa8ac75d62fa3e325caf49fd4c072a18b1fa3562694bdc4.png)

---

## Sample Input

*Hackers* Table: ![](images/ba5203e4c187e11f0c3f2237c444ad1a888e6d1eb9b9fe942316e4fd6dd479ee.png)
*Difficulty* Table: ![](images/1daa0281a335663db6736f10b5b39cd41f14dceda10c9814850621654cb45db9.png)
*Challenges* Table: ![](images/b064cee49104c434d559fc644f1a2146a44f2c3fe97c8a3a23e8b2f4ace4a1b0.png)
*Submissions* Table: ![](images/efa281db1d451a93e8db3b03ed5f72ad8349300862371737090b78ee2f9e5944.png)

## Sample Output

```
90411 Joe
```

## Explanation

Hacker *86870* got a score of *30* for challenge *71055* with a difficulty level of *2*, so *86870* earned a full score for this challenge.

Hacker *90411* got a score of *30* for challenge *71055* with a difficulty level of *2*, so *90411* earned a full score for this challenge.

Hacker *90411* got a score of *100* for challenge *66730* with a difficulty level of *6*, so *90411* earned a full score for this challenge.

Only hacker *90411* managed to earn a full score for more than one challenge, so we print the their *hacker\_id* and *name* as [formula on the original problem](https://www.hackerrank.com/challenges/full-score/problem) space-separated values.
