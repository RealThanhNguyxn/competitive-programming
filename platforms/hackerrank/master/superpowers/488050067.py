#!/bin/python3

import math
import os
import random
import re
import sys


def euler_phi(n):
    result = n
    remaining = n
    factor = 2
    while factor * factor <= remaining:
        if remaining % factor == 0:
            while remaining % factor == 0:
                remaining //= factor
            result -= result // factor
        factor += 1
    if remaining > 1:
        result -= result // remaining
    return result


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER a
#  2. INTEGER b
#

def solve(a, b):
    if b == 1:
        return 0
    if a < 5:
        return pow(2, 2 ** a, b)
    # For exponent 2^a >= 32 > log2(b), reducing the exponent modulo
    # phi(b) and adding phi(b) once keeps the result valid even when
    # 2 and b are not coprime.
    phi = euler_phi(b)
    exponent = pow(2, a, phi) + phi
    return pow(2, exponent, b)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    a = int(first_multiple_input[0])

    b = int(first_multiple_input[1])

    result = solve(a, b)

    fptr.write(str(result) + '\n')

    fptr.close()
