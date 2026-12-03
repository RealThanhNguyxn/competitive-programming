#!/bin/python3

import os
import sys

MOD = 1000000007

#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. LONG_INTEGER n
#  2. INTEGER k
#

def solve(n, k):
    # S(n) = 1^k + ... + n^k is a polynomial in n of degree k + 1,
    # so evaluate it at 0..k+1 directly and interpolate at n.
    degree = k + 1
    values = [0] * (degree + 1)
    for i in range(1, degree + 1):
        values[i] = (values[i - 1] + pow(i, k, MOD)) % MOD
    x = n % MOD
    if x <= degree:
        return values[x]
    factorial = [1] * (degree + 1)
    for i in range(1, degree + 1):
        factorial[i] = factorial[i - 1] * i % MOD
    inv_factorial = [1] * (degree + 1)
    inv_factorial[degree] = pow(factorial[degree], MOD - 2, MOD)
    for i in range(degree, 0, -1):
        inv_factorial[i - 1] = inv_factorial[i] * i % MOD
    prefix = [1] * (degree + 1)
    for i in range(degree + 1):
        prefix[i] = (x - i) % MOD
        if i:
            prefix[i] = prefix[i] * prefix[i - 1] % MOD
    suffix = [1] * (degree + 1)
    for i in range(degree, -1, -1):
        suffix[i] = (x - i) % MOD
        if i < degree:
            suffix[i] = suffix[i] * suffix[i + 1] % MOD
    result = 0
    for i in range(degree + 1):
        numerator = 1
        if i:
            numerator = numerator * prefix[i - 1] % MOD
        if i < degree:
            numerator = numerator * suffix[i + 1] % MOD
        term = values[i] * numerator % MOD
        term = term * inv_factorial[i] % MOD * inv_factorial[degree - i] % MOD
        if (degree - i) % 2:
            result = (result - term) % MOD
        else:
            result = (result + term) % MOD
    return result


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        k = int(first_multiple_input[1])

        result = solve(n, k)

        fptr.write(str(result) + '\n')

    fptr.close()
