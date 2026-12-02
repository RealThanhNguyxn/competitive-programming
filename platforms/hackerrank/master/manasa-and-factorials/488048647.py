#!/bin/python3

import math
import os
import random
import re
import sys


def trailing_zeros(m):
    # Legendre's formula: count factors of 5 in m!.
    zeros = 0
    while m >= 5:
        m //= 5
        zeros += m
    return zeros


#
# Complete the 'solve' function below.
#
# The function is expected to return a LONG_INTEGER.
# The function accepts LONG_INTEGER n as parameter.
#

def solve(n):
    # Binary search the smallest m whose factorial has at
    # least n trailing zeros; m = 5n always works.
    low = 0
    high = 5 * n
    while low < high:
        mid = (low + high) // 2
        if trailing_zeros(mid) >= n:
            high = mid
        else:
            low = mid + 1
    return low


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = solve(n)

        fptr.write(str(result) + '\n')

    fptr.close()
