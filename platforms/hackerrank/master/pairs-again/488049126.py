#!/bin/python3

import math
import os
import random
import re
import sys
from bisect import bisect_left


def build_divisors(n):
    divisors = [[] for _ in range(n + 1)]
    for d in range(1, n + 1):
        for multiple in range(d, n + 1, d):
            divisors[multiple].append(d)
    return divisors


def count_for_small_b(n, b):
    # (a, b) is satisfactory exactly when gcd(a, b) divides n
    # and the least positive solution x0 of a*x = n (mod b)
    # satisfies a*x0 <= n - b.
    count = 0
    for a in range(1, min(b, n - b + 1)):
        g = math.gcd(a, b)
        if n % g != 0:
            continue
        reduced_b = b // g
        if reduced_b == 1:
            x0 = 1
        else:
            x0 = ((n // g) * pow(a // g, -1, reduced_b)) % reduced_b
            if x0 == 0:
                x0 = reduced_b
        if a * x0 <= n - b:
            count += 1
    return count


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER n as parameter.
#

def solve(n):
    # (a, b) with a < b is satisfactory exactly when a divides
    # n - b*y for some y >= 1. Count such a for every b.
    divisors = build_divisors(n)
    half = n // 2

    total = 0
    # For b > n/2 only y = 1 is possible, and every divisor
    # of n - b is automatically smaller than b.
    for m in range(1, n - half):
        total += len(divisors[m])

    small_b_limit = min(2000, half)
    for b in range(2, small_b_limit + 1):
        total += count_for_small_b(n, b)

    for b in range(small_b_limit + 1, half + 1):
        valid_a = set()
        for m in range(n - b, 0, -b):
            divisor_list = divisors[m]
            cut = bisect_left(divisor_list, b)
            valid_a.update(divisor_list[:cut])
        total += len(valid_a)
    return total


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    n = int(input().strip())

    result = solve(n)

    fptr.write(str(result) + '\n')

    fptr.close()
