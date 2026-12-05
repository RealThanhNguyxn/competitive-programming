#!/bin/python3

import math
import os
import random
import re
import sys

# Deterministic Miller-Rabin bases, valid far beyond 10**12.
MR_BASES = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)


def is_prime(n):
    if n < 2:
        return False
    for p in MR_BASES:
        if n % p == 0:
            return n == p
    d = n - 1
    r = 0
    while d % 2 == 0:
        d //= 2
        r += 1
    for a in MR_BASES:
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(r - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


#
# Complete the 'solve' function below.
#
# The function is expected to return a STRING.
# The function accepts following parameters:
#  1. LONG_INTEGER n
#  2. LONG_INTEGER k
#

def solve(n, k):
    # The smallest sum of k primes is 2k (all twos).
    if n < 2 * k:
        return 'No'
    if k == 1:
        return 'Yes' if is_prime(n) else 'No'
    if k == 2 and n % 2 == 1:
        # An odd sum of two primes must use one 2.
        return 'Yes' if is_prime(n - 2) else 'No'
    # Otherwise fill with twos (and one three when n is odd) and
    # finish with an even remainder >= 4, which is a sum of two
    # primes by Goldbach's conjecture (verified far beyond the
    # constraints).
    return 'Yes'


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        k = int(first_multiple_input[1])

        result = solve(n, k)

        fptr.write(result + '\n')

    fptr.close()
