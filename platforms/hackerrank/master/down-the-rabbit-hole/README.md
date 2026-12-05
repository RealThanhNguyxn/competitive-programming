# Down the Rabbit Hole

[Original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole)

- **Difficulty:** Medium

Alice is feeling bored while sitting on the riverbank with her sister, when she notices a 2D White Rabbit with a 2D pocket watch run past. She follows it down a rabbit hole when suddenly she falls a long way to a curious 2D plane.

In this 2D plane she discovered she can only move using a sequence of *movements*. Those movements are limited to:

* **Scaling**, denoted as [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) (where [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) is a nonzero rational number). If Alice is currently at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), then [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) takes her to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).
* **Translation**, denoted as [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) (where [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are rational numbers). If Alice is currently at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), then [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) takes her to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).
* **Rotation**, denoted as [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) (where [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are rational numbers and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)). If Alice is currently at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), then [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) takes her to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem). In other words, [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) is a clockwise rotation about the origin, at an angle [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) where [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).
* **Flip X-axis**, denoted as [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem). If Alice is currently at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), then [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) takes her to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).
* **Flip Y-axis**, denoted as [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem). If Alice is currently at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), then [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) takes her to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).
* **Inversion**, denoted as [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) (more precisely, inversion in the unit circle). If Alice is currently at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), then [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) takes her to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).

Also, Alice discovered that when she is at [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) before she performs an inversion, she is taken to a special place called *Wonderland*. In Wonderland, performing any of the other movements (scaling, translation, rotation or flip) will return her to Wonderland, and performing an inversion moves her back to [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).

Now, Alice has a sequence of [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) such movements to make. Moreover, she performs this sequence of [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) movements a total of [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) times. Your task is to determine her final location after her adventure.

If Alice's final location is [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), it's easy to see that [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are rational. Let [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) (both in lowest terms). Understandably, [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) can be really large integers, so instead of asking for [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) we will only ask for the values [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).

**Input Format**   
The first input contains a single integer, [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), which is the number of test cases. The next lines contain the descriptions of the [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) test cases.

The first line of each test case contains four values [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem). [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are integers (described above), and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) is the initial location of Alice ([formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are rational numbers).

The next [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) lines each contains the description of a movement in the sequence, which is one of the following:

* `S c`, which denotes *scaling* ([formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) is a nonzero rational number),
* `T a b`, which denotes *translation* ([formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are rational numbers),
* `R a b`, which denotes *rotation* ([formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) are rational numbers and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)),
* `F X`, which denotes *flip X-axis*,
* `F Y`, which denotes *flip Y-axis*, and
* `I`, which denotes *inversion*.

**Output Format**   
If Alice's final location is Wonderland, output `WONDERLAND`.

If Alice's final location is [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) in irreducible form, then output the two integers [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) in a line separated by a single space. However, if either [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) or [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) is not invertible, also output `WONDERLAND`.

**Constraints**   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)   
The sum of the [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)'s in a single test file is [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)   
Each rational number is expressed in irreducible form [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) with the following constraints:   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)

**Sample Input**

```
2
3 2 0/1 0/1
T -2/1 3/1
R 3/5 4/5
I
5 1 2/1 -2/1
F X
S 3/2
T -3/1 -3/1
I
F Y
```

**Sample Output**

```
881896558 492241383
WONDERLAND
```

**Explanation**   
In the first test case, [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and the sequence of operations is [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).

[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)

Therefore, the final location is [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem). So we print:   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and:   
[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).

In the second test case, [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem), [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem) and the sequence of operations is [formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem).

[formula on the original problem](https://www.hackerrank.com/challenges/down-the-rabbit-hole/problem)

Therefore, the final location is *Wonderland*.
