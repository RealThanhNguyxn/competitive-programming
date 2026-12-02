#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return a LONG_INTEGER.
# The function accepts following parameters:
#  1. INTEGER n
#  2. INTEGER k
#

def solve(n, k):
    # Count numbers by their residue modulo k; a pair sums to
    # a multiple of k exactly when the residues add to 0 or k.
    full_cycles, remainder = divmod(n, k)

    def residue_count(r):
        if r == 0:
            return full_cycles
        return full_cycles + (1 if r <= remainder else 0)

    pairs = residue_count(0) * (residue_count(0) - 1) // 2
    for r in range(1, k // 2 + 1):
        if r == k - r:
            count = residue_count(r)
            pairs += count * (count - 1) // 2
        else:
            pairs += residue_count(r) * residue_count(k - r)
    return pairs


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        k = int(first_multiple_input[1])

        result = solve(n, k)

        fptr.write(str(result) + '\n')

    fptr.close()
