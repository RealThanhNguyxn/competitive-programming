#!/bin/python3

import math
import os
import random
import re
import sys
from bisect import bisect_right

MOD = 1000000007
MAX_N = 10 ** 18

# Cache of per-k iterate lists and their prefix sums of values/squares.
_term_cache = {}


def _terms_for(k):
    if k not in _term_cache:
        terms = []
        value = 1
        while value <= MAX_N:
            terms.append(value)
            value = value * k + 1
        prefix_values = []
        prefix_squares = []
        running_value = 0
        running_square = 0
        for term in terms:
            running_value += term
            running_square += term * term
            prefix_values.append(running_value)
            prefix_squares.append(running_square)
        _term_cache[k] = (terms, prefix_values, prefix_squares)
    return _term_cache[k]


def _prefix_sum(k, n):
    # Sum of f(k, m) for m = 1..n. Each iterate i_t contributes to
    # f(k, m) exactly when m >= i_t, giving (n + 1) * S1 - S2.
    if n <= 0:
        return 0
    terms, prefix_values, prefix_squares = _terms_for(k)
    index = bisect_right(terms, n) - 1
    if index < 0:
        return 0
    total = (n + 1) % MOD * (prefix_values[index] % MOD) % MOD
    total = (total - prefix_squares[index] % MOD) % MOD
    return total


#
# Complete the 'simplestSum' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER k
#  2. INTEGER a
#  3. INTEGER b
#

def simplestSum(k, a, b):
    return (_prefix_sum(k, b) - _prefix_sum(k, a - 1)) % MOD


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    q = int(input().strip())

    for q_itr in range(q):
        first_multiple_input = input().rstrip().split()

        k = int(first_multiple_input[0])

        a = int(first_multiple_input[1])

        b = int(first_multiple_input[2])

        result = simplestSum(k, a, b)

        fptr.write(str(result) + '\n')

    fptr.close()
