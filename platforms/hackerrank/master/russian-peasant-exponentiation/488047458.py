#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER_ARRAY.
# The function accepts following parameters:
#  1. INTEGER a
#  2. INTEGER b
#  3. LONG_INTEGER k
#  4. INTEGER m
#

def solve(a, b, k, m):
    # Binary exponentiation of the complex number a + b*i,
    # reducing both parts modulo m after every multiplication.
    result_real = 1 % m
    result_imag = 0
    base_real = a % m
    base_imag = b % m
    while k > 0:
        if k & 1:
            result_real, result_imag = (
                (result_real * base_real - result_imag * base_imag) % m,
                (result_real * base_imag + result_imag * base_real) % m,
            )
        base_real, base_imag = (
            (base_real * base_real - base_imag * base_imag) % m,
            (2 * base_real * base_imag) % m,
        )
        k >>= 1
    return [result_real, result_imag]


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    q = int(input().strip())

    for q_itr in range(q):
        first_multiple_input = input().rstrip().split()

        a = int(first_multiple_input[0])

        b = int(first_multiple_input[1])

        k = int(first_multiple_input[2])

        m = int(first_multiple_input[3])

        result = solve(a, b, k, m)

        fptr.write(' '.join(map(str, result)))
        fptr.write('\n')

    fptr.close()
