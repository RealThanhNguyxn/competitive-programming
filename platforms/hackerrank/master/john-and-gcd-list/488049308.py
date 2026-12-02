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
    # B[i] must be a multiple of both neighbouring A values,
    # so the smallest choice is their lcm (with A[1] and A[N]
    # at the ends). This also makes each adjacent gcd exact
    # whenever a solution exists, and minimises every B[i].
    b = [a[0]]
    for i in range(1, len(a)):
        b.append(a[i - 1] * a[i] // math.gcd(a[i - 1], a[i]))
    b.append(a[-1])
    return b


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        a_count = int(input().strip())

        a = list(map(int, input().rstrip().split()))

        result = solve(a)

        fptr.write(' '.join(map(str, result)))
        fptr.write('\n')

    fptr.close()
