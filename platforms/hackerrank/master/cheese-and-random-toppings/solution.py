#!/bin/python3

import math
import os
import random
import re
import sys


def small_binomial(n, r, p):
    if r < 0 or r > n:
        return 0
    numerator = 1
    denominator = 1
    for i in range(r):
        numerator = numerator * (n - i) % p
        denominator = denominator * (i + 1) % p
    return numerator * pow(denominator, p - 2, p) % p


def lucas_binomial(n, r, p):
    # Lucas' theorem: multiply binomials of base-p digits.
    result = 1
    while n > 0 or r > 0:
        n_digit = n % p
        r_digit = r % p
        if r_digit > n_digit:
            return 0
        result = result * small_binomial(n_digit, r_digit, p) % p
        n //= p
        r //= p
    return result


def prime_factors(m):
    factors = []
    divisor = 2
    while divisor * divisor <= m:
        if m % divisor == 0:
            factors.append(divisor)
            while m % divisor == 0:
                m //= divisor
        divisor += 1 if divisor == 2 else 2
    if m > 1:
        factors.append(m)
    return factors


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER n
#  2. INTEGER r
#  3. INTEGER m
#

def solve(n, r, m):
    if m == 1:
        return 0
    # Compute C(n, r) modulo each prime factor of the
    # squarefree m, then combine with the CRT.
    result = 0
    combined_modulus = 1
    for p in prime_factors(m):
        residue = lucas_binomial(n, r, p)
        # Find t with result + combined_modulus * t = residue (mod p).
        inverse = pow(combined_modulus % p, p - 2, p)
        t = (residue - result) * inverse % p
        result += combined_modulus * t
        combined_modulus *= p
        result %= combined_modulus
    return result


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        r = int(first_multiple_input[1])

        m = int(first_multiple_input[2])

        result = solve(n, r, m)

        fptr.write(str(result) + '\n')

    fptr.close()
