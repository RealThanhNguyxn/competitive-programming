#!/bin/python3

import math
import os
import random
import re
import sys


def candies_needed(children):
    # Sum of squares 1^2 + 2^2 + ... + children^2.
    return children * (children + 1) * (2 * children + 1) // 6


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts LONG_INTEGER x as parameter.
#

def solve(x):
    # Binary search the largest number of children whose
    # total candy requirement does not exceed x.
    low = 0
    high = int(round((3 * x) ** (1 / 3))) + 2
    while low < high:
        mid = (low + high + 1) // 2
        if candies_needed(mid) <= x:
            low = mid
        else:
            high = mid - 1
    return low


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        x = int(input().strip())

        result = solve(x)

        fptr.write(str(result) + '\n')

    fptr.close()
