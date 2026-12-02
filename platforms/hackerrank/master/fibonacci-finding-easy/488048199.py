#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 7


def fib_pair(n):
    # Return (Fib(n), Fib(n + 1)) for the standard Fibonacci
    # sequence with Fib(0) = 0, Fib(1) = 1, using fast doubling.
    if n == 0:
        return 0, 1
    fib_k, fib_k1 = fib_pair(n // 2)
    fib_2k = fib_k * ((2 * fib_k1 - fib_k) % MOD) % MOD
    fib_2k1 = (fib_k * fib_k + fib_k1 * fib_k1) % MOD
    if n % 2 == 0:
        return fib_2k, fib_2k1
    return fib_2k1, (fib_2k + fib_2k1) % MOD


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER a
#  2. INTEGER b
#  3. INTEGER n
#

def solve(a, b, n):
    # With F0 = a and F1 = b, F_n = a * Fib(n - 1) + b * Fib(n).
    if n == 0:
        return a % MOD
    fib_n_minus_1, fib_n = fib_pair(n - 1)
    return (a * fib_n_minus_1 + b * fib_n) % MOD


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        a = int(first_multiple_input[0])

        b = int(first_multiple_input[1])

        n = int(first_multiple_input[2])

        result = solve(a, b, n)

        fptr.write(str(result) + '\n')

    fptr.close()
