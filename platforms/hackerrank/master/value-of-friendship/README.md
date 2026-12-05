# The Value of Friendship

[Original problem](https://www.hackerrank.com/challenges/value-of-friendship)

- **Difficulty:** Hard

You're researching friendships between groups of $n$ new college students where each student is distinctly numbered from $1$ to $n$. At the beginning of the semester, no student knew any other student; instead, they met and formed individual friendships as the semester went on. The friendships between students are:

* *Bidirectional.* If student $a$ is friends with student $b$, then student $b$ is also friends with student $a$.
* *Transitive.* If student $a$ is friends with student $b$ and student $b$ is friends with student $c$, then student $a$ is friends with student $c$. In other words, two students are considered to be friends even if they are only indirectly linked through a network of mutual (i.e., directly connected) friends.

The purpose of your research is to find the maximum total value of a group's friendships, denoted by $total$. Each time a direct friendship forms between two students, you sum the number of friends that *each* of the $n$ students has and add the sum to $total$.

You are given $q$ queries, where each query is in the form of an unordered list of $m$ distinct direct friendships between $n$ students. For each query, find the maximum value of $total$ among all possible orderings of formed friendships and print it on a new line.

## Input Format

The first line contains an integer, $q$, denoting the number of queries. The subsequent lines describe each query in the following format:

1. The first line contains two space-separated integers describing the respective values of $n$ (the number of students) and $m$ (the number of distinct *direct* friendships).
2. Each of the $m$ subsequent lines contains two space-separated integers describing the respective values of $x$ and $y$ (where $x \ne y$) describing a friendship between student $x$ and student $y$.

## Constraints

* $1 \le q \le 16$
* $1 \le n \le 10^5$
* $1 \le m \le \min(\frac{n \cdot (n-1)}{2}, 2 \times 10^5)$

## Output Format

For each query, print the maximum value of $total$ on a new line.

## Sample Input 0

```
1
5 4
1 2
3 2
4 2
4 3
```

## Sample Output 0

```
32
```

## Explanation 0

![image](images/04f33d5fa783750fac6bcfafaca9b0e4c4b518e43c39d69c3bf35a251386d827.png)

The value of [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) is maximal if the students form the [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) direct friendships in the following order:

1. Students [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) become friends:   
   ![image](images/e595daa4c1bc8173aa4f0ce2594b8add3a8f6c13fda6db06ff73f1083196ab32.png)

   We then sum the number of friends that each student has to get [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem).
2. Students [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) become friends:   
   ![image](images/c9232a28f3678fc0bbc6883fe35d82db01f5245954f397adefcadccacb2f3a18.png)

   We then sum the number of friends that each student has to get [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem).
3. Students [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) become friends:   
   ![image](images/6389888726d22a7c6563c98a35530dbf71d7694c8f5e75831937c4caf60451fb.png)

   We then sum the number of friends that each student has to get [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem).
4. Students [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) become friends:   
   ![image](images/c9d9b5a8014c9da955ed4f636e22e9dfa02c77b790e8cc2d3a776438f67bc99a.png)

   We then sum the number of friends that each student has to get [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem).

When we add the sums from each step, we get [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem). We then print [formula on the original problem](https://www.hackerrank.com/challenges/value-of-friendship/problem) on a new line.
