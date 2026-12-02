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
#  1. STRING n
#  2. INTEGER p
#

def solve(n, p):
    # By Lucas' theorem, C(n, k) is not divisible by the prime
    # p exactly when every base-p digit of k is at most the
    # corresponding digit of n, giving prod(d_i + 1) such k.
    n_value = int(n)
    nonzero_count = 1
    remaining = n_value
    while remaining > 0:
        nonzero_count *= remaining % p + 1
        remaining //= p
    return (n_value + 1) - nonzero_count


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = first_multiple_input[0]

        p = int(first_multiple_input[1])

        result = solve(n, p)

        fptr.write(str(result) + '\n')

    fptr.close()
