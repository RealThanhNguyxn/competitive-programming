#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 7


def first_primes(count):
    limit = 1300000
    is_prime = bytearray(b'\x01') * (limit + 1)
    is_prime[0:2] = b'\x00\x00'
    for i in range(2, int(limit ** 0.5) + 1):
        if is_prime[i]:
            step = i
            start = i * i
            is_prime[start:limit + 1:step] = (
                b'\x00' * ((limit - start) // step + 1))
    primes = []
    for i in range(limit + 1):
        if is_prime[i]:
            primes.append(i)
            if len(primes) == count:
                break
    return primes


def prefix_products(primes, inv_squares, a, max_m):
    # The sum over divisors of sigma_1 is multiplicative, with
    # prime factor contribution sum_{k=0}^{e} sigma_1(p^k)
    # = (p^(e+2) - p - (e+1)(p-1)) / (p-1)^2 for e = a + i.
    prefix = [1] * (max_m + 1)
    result = 1
    exponent = a + 3
    e_plus_one = a + 2
    for idx in range(max_m):
        p = primes[idx]
        term = (pow(p, exponent, MOD) - p
                - e_plus_one * (p - 1)) % MOD
        result = result * term % MOD * inv_squares[idx] % MOD
        prefix[idx + 1] = result
        exponent += 1
        e_plus_one += 1
    return prefix


if __name__ == '__main__':
    data = list(map(int, sys.stdin.read().split()))
    q = data[0]
    queries = [(data[2 * i + 1], data[2 * i + 2]) for i in range(q)]

    max_m = max(m for m, _ in queries)
    primes = first_primes(max_m)
    inv_squares = [pow(p - 1, MOD - 2, MOD) ** 2 % MOD
                   for p in primes]

    # Group queries by a so each prefix product is built once.
    answers = [0] * q
    by_a = {}
    for index, (m, a) in enumerate(queries):
        by_a.setdefault(a, []).append((m, index))
    for a, group in by_a.items():
        prefix = prefix_products(primes, inv_squares, a,
                                 max(m for m, _ in group))
        for m, index in group:
            answers[index] = prefix[m]

    sys.stdout.write('\n'.join(map(str, answers)))
