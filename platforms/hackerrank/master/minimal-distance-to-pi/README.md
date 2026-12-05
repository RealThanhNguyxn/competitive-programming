# Minimal Distance to Pi

[Original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi)

- **Difficulty:** Hard

Given two long integers, $min$ and $max$, find and print a [common fraction](https://en.wikipedia.org/wiki/Fraction_%28mathematics%29#Simple.2C_common.2C_or_vulgar_fractions), $\frac{n}{d}$, such that $min \le d \le max$ and $\lvert \frac{n}{d} - \pi \rvert$ is minimal (recall that $\pi \approx 3.1415926535\,8979323846\,2643383279\,5028841971\,693993751$). If there are several fractions having minimal distance to $\pi$, choose the one with the smallest denominator.

## Input Format

Two space-separated long integers describing the respective values of $min$ and $max$.

## Constraints

* $1 \le min \le max \le 10^{15}$

## Output Format

Print your answer in the form `n/d`, where $n$ is the numerator of the fraction closest to $\pi$ and $d$ is the denominator of that fraction.

## Sample Input 0

```
1 10
```

## Sample Output 0

```
22/7
```

## Explanation 0

We must check all fractions with denominators from [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem):

* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).
* For [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem): [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), the closest fraction is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) and the distance is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem).

Of these, the closest approximation is [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) with a distance to [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem) of about [formula on the original problem](https://www.hackerrank.com/challenges/minimal-distance-to-pi/problem), so we print `22/7` as our answer.
