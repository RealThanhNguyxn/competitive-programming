#!/bin/python3

import math
import os
import sys

#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER d
#  2. INTEGER p
#

def solve(d, p):
    # (A + B)^2 = (A - B)^2 + 4AB = d^2 + 4p must be a perfect square.
    if d < 0:
        return 0
    disc = d * d + 4 * p
    if disc < 0:
        return 0
    s = math.isqrt(disc)
    if s * s != disc:
        return 0
    if s == 0:
        return 1 if d == 0 else 2
    return 2 if d == 0 else 4

if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        d = int(first_multiple_input[0])

        p = int(first_multiple_input[1])

        result = solve(d, p)

        fptr.write(str(result) + '\n')

    fptr.close()
