#!/bin/python3

import os
import sys

MOD = 1000000007

#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER p
#  2. INTEGER q
#  3. INTEGER n
#

def solve(p, q, n):
    # (q + i p)^n = A + i B has argument n * alpha, so tan(n alpha)
    # equals B / A. Compute the power modulo MOD by squaring.
    result_real = 1
    result_imag = 0
    base_real = q % MOD
    base_imag = p % MOD
    exponent = n
    while exponent:
        if exponent & 1:
            result_real, result_imag = (
                (result_real * base_real - result_imag * base_imag) % MOD,
                (result_real * base_imag + result_imag * base_real) % MOD,
            )
        base_real, base_imag = (
            (base_real * base_real - base_imag * base_imag) % MOD,
            (2 * base_real * base_imag) % MOD,
        )
        exponent >>= 1
    return result_imag * pow(result_real, MOD - 2, MOD) % MOD


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        p = int(first_multiple_input[0])

        q = int(first_multiple_input[1])

        n = int(first_multiple_input[2])

        result = solve(p, q, n)

        fptr.write(str(result) + '\n')

    fptr.close()
