#!/bin/python3

import os
import sys
from bisect import bisect_right

MOD = 10 ** 9 + 7


def build_fibonacci():
    # fibs[i] is the Zeckendorf weight of bit i: 1, 2, 3, 5, 8, ...
    fibs = [1, 2]
    while fibs[-1] <= 10 ** 18:
        fibs.append(fibs[-1] + fibs[-2])
    return fibs


FIBS = build_fibonacci()


def fibbinary(k):
    # The k-th positive integer with no two consecutive 1 bits:
    # write k in Zeckendorf representation over FIBS and read the
    # coefficients as binary digits.
    result = 0
    while k > 0:
        i = bisect_right(FIBS, k) - 1
        result |= 1 << i
        k -= FIBS[i]
    return result


# Complete the solve function below.
def solve(a):
    cache = {}
    xor_sum = 0
    for value in a:
        converted = cache.get(value)
        if converted is None:
            converted = fibbinary(value)
            cache[value] = converted
        xor_sum ^= converted
    return xor_sum % MOD


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    a_count = int(input())

    a = list(map(int, input().rstrip().split()))

    result = solve(a)

    fptr.write(str(result) + '\n')

    fptr.close()
