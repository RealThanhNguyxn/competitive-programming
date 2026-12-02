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


PRIMES = small_primes(4000)
PHI_CACHE = {}


def euler_phi(n):
    if n in PHI_CACHE:
        return PHI_CACHE[n]
    result = n
    remaining = n
    for p in PRIMES:
        if p * p > remaining:
            break
        if remaining % p == 0:
            while remaining % p == 0:
                remaining //= p
            result -= result // p
    if remaining > 1:
        result -= result // remaining
    PHI_CACHE[n] = result
    return result


def capped_power(base, exponent, cap):
    # min(base ** exponent, cap), with the convention 0 ** 0 == 1.
    if exponent == 0:
        return 1
    if base == 0:
        return 0
    result = 1
    for _ in range(exponent):
        result *= base
        if result >= cap:
            return cap
    return result


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER n1
#  2. INTEGER k1
#  3. INTEGER n2
#  4. INTEGER k2
#  5. INTEGER n
#

def solve(n1, k1, n2, k2, n):
    if n == 1:
        return 0
    # The answer is n1 ** E mod n with E = k1 * n2 ** k2.
    inner = capped_power(n2, k2, 30)
    exponent_capped = inner * k1 if inner * k1 < 30 else 30
    if exponent_capped < 30:
        # E is small enough to use directly.
        return pow(n1, exponent_capped, n)
    # For E >= 30 > log2(n), reducing E modulo phi(n) and adding
    # phi(n) once keeps the result valid even when n1 and n are
    # not coprime.
    phi = euler_phi(n)
    exponent_mod = (k1 % phi) * pow(n2, k2, phi) % phi
    return pow(n1, exponent_mod + phi, n)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n1 = int(first_multiple_input[0])

        k1 = int(first_multiple_input[1])

        n2 = int(first_multiple_input[2])

        k2 = int(first_multiple_input[3])

        n = int(first_multiple_input[4])

        result = solve(n1, k1, n2, k2, n)

        fptr.write(str(result) + '\n')

    fptr.close()
