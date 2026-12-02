#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 9
MAX_N = 5000


def build_answers():
    # Let a_n = sum_{k=0}^{n} C(n, k) * Catalan(k). Its
    # generating function satisfies A = 1/(1-x) + x*A^2, so
    # a_n = 1 + sum_{i=0}^{n-1} a_i * a_{n-1-i}. The answer
    # for n flowers excludes the empty subset: a_n - 1.
    a = [1] * (MAX_N + 1)
    for n in range(1, MAX_N + 1):
        total = 0
        pairs = n // 2
        for i in range(pairs):
            total += a[i] * a[n - 1 - i]
        total *= 2
        if n % 2 == 1:
            middle = (n - 1) // 2
            total += a[middle] * a[middle]
        a[n] = (1 + total) % MOD
    return [(value - 1) % MOD for value in a]


ANSWERS = build_answers()


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER n as parameter.
#

def solve(n):
    return ANSWERS[n]


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = solve(n)

        fptr.write(str(result) + '\n')

    fptr.close()
