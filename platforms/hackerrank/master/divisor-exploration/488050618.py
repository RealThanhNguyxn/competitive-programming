#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 7
MAX_N = 200005


def build_factorials():
    factorials = [1] * (MAX_N + 1)
    for i in range(1, MAX_N + 1):
        factorials[i] = factorials[i - 1] * i % MOD
    inv_factorials = [1] * (MAX_N + 1)
    inv_factorials[MAX_N] = pow(factorials[MAX_N], MOD - 2, MOD)
    for i in range(MAX_N, 0, -1):
        inv_factorials[i - 1] = inv_factorials[i] * i % MOD
    return factorials, inv_factorials


FACTORIALS, INV_FACTORIALS = build_factorials()
INV2 = (MOD + 1) // 2


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER m
#  2. INTEGER a
#

def solve(m, a):
    # Sum over divisors of sigma_0 is multiplicative; for p^e the
    # local factor is sum_{k=0}^{e} (k + 1) = (e + 1)(e + 2) / 2.
    # With e = a + i this gives a ratio of factorials over 2^m.
    result = FACTORIALS[a + m + 1] * INV_FACTORIALS[a + 1] % MOD
    result = result * FACTORIALS[a + m + 2] % MOD
    result = result * INV_FACTORIALS[a + 2] % MOD
    result = result * pow(INV2, m, MOD) % MOD
    return result


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    d = int(input().strip())

    for d_itr in range(d):
        first_multiple_input = input().rstrip().split()

        m = int(first_multiple_input[0])

        a = int(first_multiple_input[1])

        result = solve(m, a)

        fptr.write(str(result) + '\n')

    fptr.close()
