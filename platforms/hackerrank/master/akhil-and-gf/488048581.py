#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. LONG_INTEGER n
#  2. INTEGER m
#

def solve(n, m):
    # Build the repunit of n ones by divide and conquer:
    # R(2k) = R(k) * (10^k + 1) and R(2k + 1) = R(2k) * 10 + 1,
    # tracking 10^k modulo m alongside R(k).
    def repunit_and_power(k):
        if k == 1:
            return 1 % m, 10 % m
        if k % 2 == 0:
            repunit_half, power_half = repunit_and_power(k // 2)
            repunit = repunit_half * (power_half + 1) % m
            power = power_half * power_half % m
            return repunit, power
        repunit_prev, power_prev = repunit_and_power(k - 1)
        return (repunit_prev * 10 + 1) % m, power_prev * 10 % m

    return repunit_and_power(n)[0]


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        m = int(first_multiple_input[1])

        result = solve(n, m)

        fptr.write(str(result) + '\n')

    fptr.close()
