# Unfriendly Numbers

[Original problem](https://www.hackerrank.com/challenges/unfriendly-numbers)

- **Difficulty:** Hard

Given $1$ *friendly* number and $n$ *unfriendly* numbers, determine how many numbers are divisors of the friendly number but *not* the unfriendly numbers.

## Input Format

The first line contains $2$ space-separated integers, $n$ (the number of unfriendly numbers) and $f$ (the friendly number), respectively.
The second line contains $n$ space-separated unfriendly numbers.

## Constraints

* $1 \le n \le 10^6$
* $1 \le f \le 10^{13}$
* $1 \le \textit{unfriendly numbers} \le 10^{18}$

## Output Format

Print the the number of unique divisors of $f$ (i.e.: divisors that are not shared with those of the unfriendly numbers) as a single integer.

## Sample Input

```
8 16
2 5 7 4 3 8 3 18
```

## Sample Output

```
1
```

## Explanation

There are [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) unfriendly numbers: [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem).   
Our friendly number, [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), is [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), and its even divisors are [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem).

Let [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) be the number of friendly divisors that are not also unfriendly divisors. Let's determine which divisors of [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) are not also divisors of the unfriendly numbers:

* [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) is a divisor of all unfriendly numbers, so we disregard it.
* [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) is a divisor of unfriendly numbers [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), so we disregard it.
* [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) is a divisor of unfriendly numbers [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), so we disregard it.
* [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) is a divisor of unfriendly number [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem), so we disregard it.
* [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) is not a divisor of any unfriendly number, so we increment [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem).

As there are no more friendly divisors to check, we print the value of [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem) (which is [formula on the original problem](https://www.hackerrank.com/challenges/unfriendly-numbers/problem)) on a new line.
