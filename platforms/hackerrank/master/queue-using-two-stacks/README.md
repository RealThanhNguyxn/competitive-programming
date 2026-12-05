# Queue using Two Stacks

[Original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks)

- **Difficulty:** Medium

A [queue](https://en.wikipedia.org/wiki/Queue_%28abstract_data_type%29) is an abstract data type that maintains the order in which elements were added to it, allowing the oldest elements to be removed from the front and new elements to be added to the rear. This is called a *First-In-First-Out* (FIFO) data structure because the first element added to the queue (i.e., the one that has been waiting the longest) is always the first one to be removed.

A basic queue has the following operations:

* *Enqueue*: add a new element to the end of the queue.
* *Dequeue*: remove the element from the front of the queue and return it.

In this challenge, you must first implement a queue using *two stacks*. Then process $q$ queries, where each query is one of the following $3$ types:

1. `1 x`: Enqueue element $x$ into the end of the queue.
2. `2`: Dequeue the element at the front of the queue.
3. `3`: Print the element at the front of the queue.

## Input Format

The first line contains a single integer, $q$, denoting the number of queries.   
Each line $i$ of the $q$ subsequent lines contains a single query in the form described in the problem statement above. All three queries start with an integer denoting the query $type$, but only query $1$ is followed by an additional space-separated value, $x$, denoting the value to be enqueued.

## Constraints

* $1 \le q \le 10^5$
* $1 \le type \le 3$
* $1 \le |x| \le 10^9$
* It is guaranteed that a valid answer always exists for each query of type $3$.

## Output Format

For each query of type $3$, print the value of the element at the front of the queue on a new line.

## Sample Input

```
STDIN   Function
-----   --------
10      q = 10 (number of queries)
1 42    1st query, enqueue 42
2       dequeue front element
1 14    enqueue 42
3       print the front element
1 28    enqueue 28
3       print the front element
1 60    enqueue 60
1 78    enqueue 78
2       dequeue front element
2       dequeue front element
```

## Sample Output

```
14
14
```

## Explanation

Perform the following sequence of actions:

1. Enqueue [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
2. Dequeue the value at the head of the queue, [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
3. Enqueue [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
4. Print the value at the head of the queue, [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
5. Enqueue [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
6. Print the value at the head of the queue, [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
7. Enqueue [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
8. Enqueue [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
9. Dequeue the value at the head of the queue, [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
10. Dequeue the value at the head of the queue, [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem); [formula on the original problem](https://www.hackerrank.com/challenges/queue-using-two-stacks/problem).
