#!/bin/python3

import math
import os
import random
import re
import sys


def distinct_prime_factors(n):
    factors = []
    divisor = 2
    while divisor * divisor <= n:
        if n % divisor == 0:
            factors.append(divisor)
            while n % divisor == 0:
                n //= divisor
        divisor += 1 if divisor == 2 else 2
    if n > 1:
        factors.append(n)
    return factors


if __name__ == '__main__':
    first_multiple_input = input().rstrip().split()

    n = int(first_multiple_input[0])

    k = int(first_multiple_input[1])

    A = list(map(int, input().rstrip().split()))

    # A union {l} stays awesome exactly when l shares a prime
    # factor with g = gcd of A (l = 0 always works), so take
    # the largest multiple of any such prime up to k.
    g = 0
    for value in A:
        g = math.gcd(g, value)

    answer = 0
    for prime in distinct_prime_factors(g):
        answer = max(answer, (k // prime) * prime)

    print(answer)
