#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'summingSeries' function below.
#
# The function is expected to return an INTEGER.
# The function accepts LONG_INTEGER n as parameter.
#

MOD = 10 ** 9 + 7


def summingSeries(n):
    # The series telescopes: S_n = n^2.
    n %= MOD
    return (n * n) % MOD


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = summingSeries(n)

        fptr.write(str(result) + '\n')

    fptr.close()
