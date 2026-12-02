#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'strangeGrid' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER r
#  2. INTEGER c
#

def strangeGrid(r, c):
    # Row pairs repeat every two rows, offset by 10; even rows
    # hold the odd numbers, odd rows the even numbers.
    value = ((r - 1) // 2) * 10 + (c - 1) * 2
    if r % 2 == 0:
        value += 1
    return value


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    r = int(first_multiple_input[0])

    c = int(first_multiple_input[1])

    result = strangeGrid(r, c)

    fptr.write(str(result) + '\n')

    fptr.close()
