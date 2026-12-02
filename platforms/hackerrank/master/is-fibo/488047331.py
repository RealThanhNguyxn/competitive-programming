#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'isFibo' function below.
#
# The function is expected to return a STRING.
# The function accepts LONG_INTEGER n as parameter.
#

def is_perfect_square(x):
    root = math.isqrt(x)
    return root * root == x


def isFibo(n):
    # n is a Fibonacci number exactly when 5n^2 + 4 or 5n^2 - 4
    # is a perfect square.
    if is_perfect_square(5 * n * n + 4) or is_perfect_square(5 * n * n - 4):
        return 'IsFibo'
    return 'IsNotFibo'


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = isFibo(n)

        fptr.write(result + '\n')

    fptr.close()
