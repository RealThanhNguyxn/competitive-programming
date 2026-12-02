#!/bin/python3

import math
import os
import random
import re
import sys

PRIME_DIGITS = (2, 3, 5, 7)
# Deterministic Miller-Rabin bases, valid well beyond 10**15.
MR_BASES = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)


def is_prime(n):
    if n < 2:
        return False
    for p in MR_BASES:
        if n % p == 0:
            return n == p
    d = n - 1
    r = 0
    while d % 2 == 0:
        d //= 2
        r += 1
    for a in MR_BASES:
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(r - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def count_megaprimes(first, last):
    count = 0
    min_len = len(str(first))
    max_len = len(str(last))
    # Suffix bounds for pruning: smallest/largest numbers made of
    # prime digits with a given number of remaining positions.
    repunit = [0] * (max_len + 1)
    for i in range(1, max_len + 1):
        repunit[i] = repunit[i - 1] * 10 + 1

    def generate(pos, length, value):
        nonlocal count
        remaining = length - pos
        scale = 10 ** remaining
        low = value * scale + 2 * repunit[remaining]
        high = value * scale + 7 * repunit[remaining]
        if high < first or low > last:
            return
        if remaining == 0:
            if first <= value <= last and is_prime(value):
                count += 1
            return
        for digit in PRIME_DIGITS:
            # A multi-digit prime cannot end in 2 or 5.
            if remaining == 1 and length > 1 and digit in (2, 5):
                continue
            generate(pos + 1, length, value * 10 + digit)

    for length in range(min_len, max_len + 1):
        generate(0, length, 0)
    return count


if __name__ == '__main__':
    first_multiple_input = input().rstrip().split()

    first = int(first_multiple_input[0])

    last = int(first_multiple_input[1])

    print(count_megaprimes(first, last))
