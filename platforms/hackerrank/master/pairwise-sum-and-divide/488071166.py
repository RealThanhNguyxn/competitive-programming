#!/bin/python3

import os
import sys

#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER_ARRAY a as parameter.
#

def solve(a):
    # floor((x + y) / (x * y)) is 2 for (1, 1), 1 when exactly one
    # of x, y is 1 or when x = y = 2, and 0 otherwise.
    ones = a.count(1)
    twos = a.count(2)
    n = len(a)
    return ones * (ones - 1) + ones * (n - ones) + twos * (twos - 1) // 2

if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        a_count = int(input().strip())

        a = list(map(int, input().rstrip().split()))

        result = solve(a)

        fptr.write(str(result) + '\n')

    fptr.close()
