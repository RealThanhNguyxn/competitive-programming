#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 1000007


def primes_up_to(limit):
    if limit < 2:
        return []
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
# The function accepts INTEGER n as parameter.
#

def solve(n):
    # With M = N!, solutions correspond to divisors of M^2
    # via (x - M)(y - M) = M^2, so the count is the divisor
    # count of M^2: the product of (2e_p + 1) over primes,
    # where e_p is the exponent of p in N! (Legendre).
    result = 1
    for p in primes_up_to(n):
        exponent = 0
        remaining = n
        while remaining:
            remaining //= p
            exponent += remaining
        result = result * (2 * exponent + 1) % MOD
    return result


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    n = int(input().strip())

    result = solve(n)

    fptr.write(str(result) + '\n')

    fptr.close()
