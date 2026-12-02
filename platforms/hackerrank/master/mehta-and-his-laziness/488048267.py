#!/bin/python3

import math
import os
import random
import re
import sys


def build_spf(limit):
    spf = list(range(limit + 1))
    for i in range(2, int(limit ** 0.5) + 1):
        if spf[i] == i:
            for j in range(i * i, limit + 1, i):
                if spf[j] == j:
                    spf[j] = i
    return spf


def exponents(n, spf):
    result = {}
    while n > 1:
        prime = spf[n]
        count = 0
        while n % prime == 0:
            n //= prime
            count += 1
        result[prime] = count
    return result


#
# Complete the 'solve' function below.
#
# The function is expected to return a STRING.
# The function accepts INTEGER n as parameter.
#

def solve(n, spf):
    factors = exponents(n, spf)
    proper_divisors = 1
    for exponent in factors.values():
        proper_divisors *= exponent + 1
    proper_divisors -= 1

    # Even square divisors: the exponent of 2 is even and at
    # least 2, every odd prime's exponent is even.
    even_squares = factors.get(2, 0) // 2
    for prime, exponent in factors.items():
        if prime != 2:
            even_squares *= exponent // 2 + 1
    # Exclude n itself when it is an even perfect square.
    root = math.isqrt(n)
    if root * root == n and n % 2 == 0:
        even_squares -= 1

    if even_squares == 0:
        return '0'
    common = math.gcd(even_squares, proper_divisors)
    return '{}/{}'.format(even_squares // common,
                          proper_divisors // common)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    queries = [int(input().strip()) for _ in range(t)]
    spf = build_spf(max(queries))

    for n in queries:
        fptr.write(solve(n, spf) + '\n')

    fptr.close()
