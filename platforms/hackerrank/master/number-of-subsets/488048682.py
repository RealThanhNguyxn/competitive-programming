#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 7


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts LONG_INTEGER n as parameter.
#

def solve(n):
    # Subsets correspond to choices of the 2^n vectors of
    # GF(2)^n; those with xor-sum zero form a space of
    # dimension 2^n - n, giving 2^(2^n - n) subsets.
    exponent = (pow(2, n, MOD - 1) - n) % (MOD - 1)
    return pow(2, exponent, MOD)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = solve(n)

        fptr.write(str(result) + '\n')

    fptr.close()
