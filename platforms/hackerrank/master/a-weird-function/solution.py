#!/bin/python3

import math
import os
import random
import re
import sys
from bisect import bisect_left, bisect_right

MAX_R = 10 ** 12


def build_tables():
    # Triangular numbers T_j = j * (j + 1) // 2 up to MAX_R.
    triangular = []
    j = 1
    while j * (j + 1) // 2 <= MAX_R:
        triangular.append(j * (j + 1) // 2)
        j += 1
    max_j = len(triangular)
    # Euler's totient up to max_j + 1 by a linear sieve.
    limit = max_j + 1
    phi = [0] * (limit + 1)
    phi[1] = 1
    primes = []
    is_composite = bytearray(limit + 1)
    for i in range(2, limit + 1):
        if not is_composite[i]:
            primes.append(i)
            phi[i] = i - 1
        for p in primes:
            if i * p > limit:
                break
            is_composite[i * p] = 1
            if i % p == 0:
                phi[i * p] = phi[i] * p
                break
            phi[i * p] = phi[i] * (p - 1)
    # phi(T_j): the two factors of T_j below are coprime.
    prefix = []
    running = 0
    for index, _ in enumerate(triangular):
        j = index + 1
        if j % 2 == 0:
            value = phi[j // 2] * phi[j + 1]
        else:
            value = phi[j] * phi[(j + 1) // 2]
        running += value
        prefix.append(running)
    return triangular, prefix


TRIANGULAR, PREFIX = build_tables()


#
# Complete the 'solve' function below.
#
# The function is expected to return a LONG_INTEGER.
# The function accepts following parameters:
#  1. LONG_INTEGER l
#  2. LONG_INTEGER r
#

def solve(l, r):
    # The inner loops contribute phi(i) exactly when i is a
    # triangular number, so sum phi(T_j) over T_j in [l, r].
    lo = bisect_left(TRIANGULAR, l)
    hi = bisect_right(TRIANGULAR, r) - 1
    if hi < lo:
        return 0
    total = PREFIX[hi]
    if lo > 0:
        total -= PREFIX[lo - 1]
    return total


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        l = int(first_multiple_input[0])

        r = int(first_multiple_input[1])

        result = solve(l, r)

        fptr.write(str(result) + '\n')

    fptr.close()
