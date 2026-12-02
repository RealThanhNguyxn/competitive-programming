#!/bin/python3

import math
import os
import random
import re
import sys


def small_primes(limit):
    is_prime = bytearray(b'\x01') * (limit + 1)
    is_prime[0:2] = b'\x00\x00'
    for i in range(2, int(limit ** 0.5) + 1):
        if is_prime[i]:
            step = i
            start = i * i
            is_prime[start:limit + 1:step] = (
                b'\x00' * ((limit - start) // step + 1))
    return [i for i in range(limit + 1) if is_prime[i]]


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER n
#  2. INTEGER m
#

def solve(n, m):
    # Segmented sieve over [n, m] using primes up to sqrt(m).
    size = m - n + 1
    is_prime = bytearray(b'\x01') * size
    for p in small_primes(int(m ** 0.5) + 1):
        start = max(p * p, ((n + p - 1) // p) * p)
        if start > m:
            continue
        is_prime[start - n:size:p] = b'\x00' * ((m - start) // p + 1)
    if n == 1:
        is_prime[0] = 0
    twin_pairs = 0
    for i in range(size - 2):
        if is_prime[i] and is_prime[i + 2]:
            twin_pairs += 1
    return twin_pairs


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    n = int(first_multiple_input[0])

    m = int(first_multiple_input[1])

    result = solve(n, m)

    fptr.write(str(result) + '\n')

    fptr.close()
