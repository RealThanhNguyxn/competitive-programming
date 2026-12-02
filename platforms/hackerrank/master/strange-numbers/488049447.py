#!/bin/python3

import math
import os
import random
import re
import sys
from bisect import bisect_left, bisect_right


def generate_strange_numbers(limit):
    # Every strange number above 9 has the form y * d where
    # y is strange, d is the digit length of the result.
    strange = set(range(10))
    stack = list(range(1, 10))
    while stack:
        y = stack.pop()
        for d in range(2, 20):
            x = y * d
            if x > limit:
                break
            if len(str(x)) == d and x not in strange:
                strange.add(x)
                stack.append(x)
    return sorted(strange)


STRANGE_NUMBERS = generate_strange_numbers(10 ** 18)


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. LONG_INTEGER l
#  2. LONG_INTEGER r
#

def solve(l, r):
    return (bisect_right(STRANGE_NUMBERS, r)
            - bisect_left(STRANGE_NUMBERS, l))


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        l = int(first_multiple_input[0])

        r = int(first_multiple_input[1])

        result = solve(l, r)

        fptr.write(str(result) + '\n')

    fptr.close()
