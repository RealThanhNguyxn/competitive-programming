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
# The function accepts INTEGER_ARRAY a as parameter.
#

def solve(a):
    # A valid subset exists exactly when the distinct elements
    # together have gcd 1, since that whole set is then valid
    # and every subset's gcd is a multiple of the overall gcd.
    overall_gcd = 0
    for value in set(a):
        overall_gcd = math.gcd(overall_gcd, value)
    return 'YES' if overall_gcd == 1 else 'NO'


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        a_count = int(input().strip())

        a = list(map(int, input().rstrip().split()))

        result = solve(a)

        fptr.write(result + '\n')

    fptr.close()
