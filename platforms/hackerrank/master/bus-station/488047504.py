#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER_ARRAY.
# The function accepts INTEGER_ARRAY a as parameter.
#

def solve(a):
    # A bus size x works exactly when every multiple of x up to
    # the total is a prefix sum, so trips can end there.
    prefix_sums = set()
    running_total = 0
    for group_size in a:
        running_total += group_size
        prefix_sums.add(running_total)
    total = running_total

    valid_sizes = []
    for size in sorted(prefix_sums):
        if total % size != 0:
            continue
        if all(multiple in prefix_sums
               for multiple in range(size, total, size)):
            valid_sizes.append(size)
    return valid_sizes


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    a_count = int(input().strip())

    a = list(map(int, input().rstrip().split()))

    result = solve(a)

    fptr.write(' '.join(map(str, result)))
    fptr.write('\n')

    fptr.close()
