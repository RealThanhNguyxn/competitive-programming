#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 7
MAX_N = 100000


def build_tables():
    phi = [0] * (MAX_N + 1)
    phi[1] = 1
    primes = []
    is_composite = bytearray(MAX_N + 1)
    for i in range(2, MAX_N + 1):
        if not is_composite[i]:
            primes.append(i)
            phi[i] = i - 1
        for p in primes:
            if i * p > MAX_N:
                break
            is_composite[i * p] = 1
            if i % p == 0:
                phi[i * p] = phi[i] * p
                break
            phi[i * p] = phi[i] * (p - 1)
    inverses = [1] * (MAX_N + 2)
    for i in range(2, MAX_N + 2):
        inverses[i] = MOD - MOD // i * inverses[MOD % i] % MOD
    return phi, inverses


PHI, INVERSES = build_tables()


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER_ARRAY n as parameter.
#

def solve(n):
    # Sum of gcd over the grid equals sum_d phi(d) * prod_k (n_k // d).
    # The product changes only where some n_k // d changes; sweep d
    # upward, applying each quotient change as a multiplier event.
    limit = min(n)
    counts = {}
    for value in n:
        counts[value] = counts.get(value, 0) + 1
    multiplier = [1] * (limit + 2)
    product = 1
    for value, count in counts.items():
        product = product * pow(value, count, MOD) % MOD
        d = 1
        previous_q = value
        while d <= value:
            q = value // d
            range_end = value // q
            if d > 1 and d <= limit:
                ratio = q * INVERSES[previous_q] % MOD
                multiplier[d] = multiplier[d] * pow(ratio, count, MOD) % MOD
            previous_q = q
            d = range_end + 1
    answer = 0
    for d in range(1, limit + 1):
        if d > 1:
            product = product * multiplier[d] % MOD
        answer = (answer + PHI[d] * product) % MOD
    return answer


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n_count = int(input().strip())

        n = list(map(int, input().rstrip().split()))

        result = solve(n)

        fptr.write(str(result) + '\n')

    fptr.close()
