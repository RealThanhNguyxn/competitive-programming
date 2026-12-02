#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'closestNumber' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER a
#  2. INTEGER b
#  3. INTEGER x
#

def closestNumber(a, b, x):
    if b < 0 and a > 1:
        # a^b <= 1/2, so 0 is the closest multiple of x
        # (and wins the tie when a^b is exactly 1/2 and x is 1).
        return 0
    value = 1 if a == 1 else pow(a, b)
    lower_multiple = (value // x) * x
    upper_multiple = lower_multiple + x
    # Ties go to the smaller multiple.
    if value - lower_multiple <= upper_multiple - value:
        return lower_multiple
    return upper_multiple


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        a = int(first_multiple_input[0])

        b = int(first_multiple_input[1])

        x = int(first_multiple_input[2])

        result = closestNumber(a, b, x)

        fptr.write(str(result) + '\n')

    fptr.close()
