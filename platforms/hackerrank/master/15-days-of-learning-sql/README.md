# 15 Days of Learning SQL

[Original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql)

- **Difficulty:** Hard

Julia conducted a $15$ days of learning SQL contest. The start date of the contest was *March 01, 2016* and the end date was *March 15, 2016*.

Write a query to print total number of unique hackers who made at least $1$ submission each day (starting on the first day of the contest), and find the *hacker\_id* and *name* of the hacker who made maximum number of submissions each day. If more than one such hacker has a maximum number of submissions, print the lowest *hacker\_id*. The query should print this information for each day of the contest, sorted by the date.

---

## Input Format

The following tables hold contest data:

* *Hackers:* The *hacker\_id* is the id of the hacker, and *name* is the name of the hacker.![](https://s3.amazonaws.com/hr-challenge-images/19597/1458511164-12adec3b8b-ScreenShot2016-03-21at3.26.47AM.png)
* *Submissions:* The *submission\_date* is the date of the submission, *submission\_id* is the id of the submission, *hacker\_id* is the id of the hacker who made the submission, and *score* is the score of the submission. ![](https://s3.amazonaws.com/hr-challenge-images/19597/1458511251-0b534030b9-ScreenShot2016-03-21at3.26.56AM.png)

## Sample Input

For the following sample input, assume that the end date of the contest was *March 06, 2016*.

*Hackers* Table: ![](https://s3.amazonaws.com/hr-challenge-images/19597/1458511957-814a2c7bf2-ScreenShot2016-03-21at3.27.06AM.png) *Submissions* Table: ![](https://s3.amazonaws.com/hr-challenge-images/19597/1458512015-ff6a708164-ScreenShot2016-03-21at3.27.21AM.png)

## Sample Output

```
2016-03-01 4 20703 Angela
2016-03-02 2 79722 Michael
2016-03-03 2 20703 Angela
2016-03-04 2 20703 Angela
2016-03-05 1 36396 Frank
2016-03-06 1 20703 Angela
```

## Explanation

On *March 01, 2016* hackers [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made submissions. There are [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) unique hackers who made at least one submission each day. As each hacker made one submission, [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) is considered to be the hacker who made maximum number of submissions on this day. The name of the hacker is *Angela*.

On *March 02, 2016* hackers [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made submissions. Now [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) were the only ones to submit every day, so there are [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) unique hackers who made at least one submission each day. [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) submissions, and name of the hacker is *Michael*.

On *March 03, 2016* hackers [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made submissions. Now [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) were the only ones, so there are [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) unique hackers who made at least one submission each day. As each hacker made one submission so [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) is considered to be the hacker who made maximum number of submissions on this day. The name of the hacker is *Angela*.

On *March 04, 2016* hackers [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made submissions. Now [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) only submitted each day, so there are [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) unique hackers who made at least one submission each day. As each hacker made one submission so [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) is considered to be the hacker who made maximum number of submissions on this day. The name of the hacker is *Angela*.

On *March 05, 2016* hackers [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem), [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made submissions. Now [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) only submitted each day, so there is only [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) unique hacker who made at least one submission each day. [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) submissions and name of the hacker is *Frank*.

On *March 06, 2016* only [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made submission, so there is only [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) unique hacker who made at least one submission each day. [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) made [formula on the original problem](https://www.hackerrank.com/challenges/15-days-of-learning-sql/problem) submission and name of the hacker is *Angela*.
