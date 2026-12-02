#!/bin/python3

import math
import os
import random
import re
import sys
from math import isqrt


def mobius_sieve(limit):
    mu = [0] * (limit + 1)
    mu[1] = 1
    primes = []
    is_composite = bytearray(limit + 1)
    for i in range(2, limit + 1):
        if not is_composite[i]:
            primes.append(i)
            mu[i] = -1
        for p in primes:
            if i * p > limit:
                break
            is_composite[i * p] = 1
            if i % p == 0:
                mu[i * p] = 0
                break
            mu[i * p] = -mu[i]
    return mu


def summatory_two_pow_omega(n):
    # Sum_{k<=n} 2^omega(k) = sum_{d<=n} |mu(d)| * floor(n / d),
    # evaluated directly for small d and grouped by quotient for
    # large d, using Q(x) = #{squarefree <= x}.
    direct_limit = min(n, 10 ** 6)
    mu = mobius_sieve(max(direct_limit, isqrt(n) + 1))
    total = 0
    for d in range(1, direct_limit + 1):
        if mu[d]:
            total += n // d
    if direct_limit >= n:
        return total
    square_terms = [(i * i, mu[i]) for i in range(1, isqrt(n) + 1)
                    if mu[i] != 0]
    q_cache = {}

    def squarefree_count(x):
        cached = q_cache.get(x)
        if cached is not None:
            return cached
        result = 0
        for i_squared, mu_i in square_terms:
            if i_squared > x:
                break
            result += mu_i * (x // i_squared)
        q_cache[x] = result
        return result

    d = direct_limit + 1
    while d <= n:
        quotient = n // d
        range_end = n // quotient
        total += quotient * (squarefree_count(range_end)
                             - squarefree_count(d - 1))
        d = range_end + 1
    return total


def solve(n):
    # f(k) = 2^(omega(k) - 1) - 1 for k >= 2, and f(1) = 0, so
    # sum f(k) = (sum 2^omega(k) - 1) / 2 - (n - 1).
    if n <= 1:
        return 0
    total = summatory_two_pow_omega(n)
    return (total - 1) // 2 - (n - 1)


if __name__ == '__main__':
    n = int(input().strip())
    print(solve(n))
