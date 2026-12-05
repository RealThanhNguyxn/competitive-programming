#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return a STRING.
# The function accepts LONG_INTEGER i as parameter.
#

def solve(i):
    # Student j attends on day i exactly when floor(i / j) is
    # odd, so N(i) has the same parity as the divisor summatory
    # sum, which is odd exactly when floor(sqrt(i)) is odd.
    return 'odd' if math.isqrt(i) % 2 == 1 else 'even'


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        i = int(input().strip())

        result = solve(i)

        fptr.write(result + '\n')

    fptr.close()
