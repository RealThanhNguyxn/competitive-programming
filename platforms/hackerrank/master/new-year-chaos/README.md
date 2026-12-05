# New Year Chaos

[Original problem](https://www.hackerrank.com/challenges/new-year-chaos)

- **Difficulty:** Medium

It is New Year's Day and people are in line for the Wonderland rollercoaster ride. Each person wears a sticker indicating their *initial* position in the queue from $1$ to $n$. Any person can bribe the person *directly in front* of them to swap positions, but they still wear their original sticker. One person can bribe *at most two others*.

Determine the minimum number of bribes that took place to get to a given queue order. Print the number of bribes, or, if anyone has bribed more than two people, print `Too chaotic`.

**Example**

$q = [1, 2, 3, 5, 4, 6, 7, 8]$

If person $5$ bribes person $4$, the queue will look like this: $1, 2, 3, 5, 4, 6, 7, 8$. Only $1$ bribe is required. Print `1`.

$q = [4, 1, 2, 3]$

Person $4$ had to bribe $3$ people to get to the current position. Print `Too chaotic`.

**Function Description**

Complete the function *minimumBribes* in the editor below.

minimumBribes has the following parameter(s):

* *int q[n]*: the positions of the people after all bribes

**Returns**

* No value is returned. Print the minimum number of bribes necessary or `Too chaotic` if someone has bribed more than $2$ people.

## Input Format

The first line contains an integer $t$, the number of test cases.

Each of the next $t$ pairs of lines are as follows:   
- The first line contains an integer $t$, the number of people in the queue   
- The second line has $n$ space-separated integers describing the final state of the queue.

## Constraints

* $1 \le t \le 10$
* $1 \le n \le 10^5$

**Subtasks**

For $60\%$ score $1 \le n \le 10^3$  
For $100\%$ score $1 \le n \le 10^5$

## Sample Input

```
STDIN       Function
-----       --------
2           t = 2
5           n = 5
2 1 5 3 4   q = [2, 1, 5, 3, 4]
5           n = 5
2 5 1 3 4   q = [2, 5, 1, 3, 4]
```

## Sample Output

```
3
Too chaotic
```

## Explanation

**Test Case 1**

The initial state:

![](images/8dbda918fe76120167efe8bfb5d77cb52e3f60a9fec5fb11c4accd90da52c279.png "pic1(1).png")

After person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem) moves one position ahead by bribing person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem):

![](images/3823883df03c1297231d4b7957ee452e4e4d7932ed6b471a75eca83ef90643b1.png "pic2.png")

Now person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem) moves another position ahead by bribing person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem):

![](images/e1f3e2cda243bedb188df9478072e4b0fe754fbcd38b399ca74f5d66c9f96e2a.png "pic3.png")

And person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem) moves one position ahead by bribing person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem):

![](images/9ef707a092b0525a314eb0104755709c19aaa2af99dd6467cf42c4e305f14cc3.png "pic5.png")

So the final state is [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem) after three bribing operations.

**Test Case 2**

No person can bribe more than two people, yet it appears person [formula on the original problem](https://www.hackerrank.com/challenges/new-year-chaos/problem) has done so. It is not possible to achieve the input state.
