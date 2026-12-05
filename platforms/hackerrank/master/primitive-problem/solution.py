#!/bin/python3

import math
import os
import random
import re
import sys


def factorize(n):
    factors = {}
    divisor = 2
    while divisor * divisor <= n:
        while n % divisor == 0:
            factors[divisor] = factors.get(divisor, 0) + 1
            n //= divisor
        divisor += 1 if divisor == 2 else 2
    if n > 1:
        factors[n] = factors.get(n, 0) + 1
    return factors


def is_primitive_root(g, p, prime_factors):
    # g has order p - 1 exactly when no smaller exponent
    # (p - 1) / q, for q a prime factor of p - 1, gives 1.
    for q in prime_factors:
        if pow(g, (p - 1) // q, p) == 1:
            return False
    return True


if __name__ == '__main__':
    p = int(input().strip())

    factors = factorize(p - 1)

    smallest_root = 2
    while not is_primitive_root(smallest_root, p, factors):
        smallest_root += 1

    # The number of primitive roots is phi(p - 1).
    root_count = p - 1
    for q in factors:
        root_count = root_count // q * (q - 1)

    print(smallest_root, root_count)
