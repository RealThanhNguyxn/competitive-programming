#!/bin/python3

import math
import os
import random
import re
import sys

MODULUS = 142857
# 142857 = 27 * 11 * 13 * 37 (pairwise coprime prime powers).
PRIME_POWERS = ((3, 3, 27), (11, 1, 11), (13, 1, 13), (37, 1, 37))


def build_tables():
    tables = []
    for p, q, pq in PRIME_POWERS:
        # fact[i] = product of integers <= i coprime to p, mod p^q.
        fact = [1] * (pq + 1)
        for i in range(1, pq + 1):
            fact[i] = fact[i - 1] * i % pq if i % p else fact[i - 1]
        tables.append(fact)
    coefficients = []
    for p, q, pq in PRIME_POWERS:
        rest = MODULUS // pq
        coefficients.append(rest * pow(rest, -1, pq) % MODULUS)
    return tables, coefficients


TABLES, CRT_COEFFICIENTS = build_tables()


def unit_part(n, p, pq, fact):
    # Product of 1..n with all factors of p removed, modulo p^q.
    result = 1
    block = fact[pq]
    while n > 0:
        result = result * pow(block, n // pq, pq) % pq
        result = result * fact[n % pq] % pq
        n //= p
    return result


def ncr_mod_prime_power(n, r, p, q, pq, fact):
    # Exponent of p in C(n, r): number of borrows subtracting r
    # from n in base p (Kummer's theorem).
    exponent = 0
    borrow = 0
    nn, rr = n, r
    while nn > 0:
        if rr % p + borrow > nn % p:
            exponent += 1
            borrow = 1
        else:
            borrow = 0
        nn //= p
        rr //= p
    if exponent >= q:
        return 0
    result = unit_part(n, p, pq, fact)
    result = result * pow(unit_part(r, p, pq, fact), -1, pq) % pq
    result = result * pow(unit_part(n - r, p, pq, fact), -1, pq) % pq
    return result * pow(p, exponent, pq) % pq


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER n
#  2. INTEGER r
#

def solve(n, r):
    if r < 0 or r > n:
        return 0
    if r == 0 or r == n:
        return 1
    if r == 1 or r == n - 1:
        return n % MODULUS
    total = 0
    for (p, q, pq), fact, coefficient in zip(
            PRIME_POWERS, TABLES, CRT_COEFFICIENTS):
        residue = ncr_mod_prime_power(n, r, p, q, pq, fact)
        total = (total + residue * coefficient) % MODULUS
    return total


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        r = int(first_multiple_input[1])

        result = solve(n, r)

        fptr.write(str(result) + '\n')

    fptr.close()
