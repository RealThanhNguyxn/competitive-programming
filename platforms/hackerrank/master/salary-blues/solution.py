#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return a LONG_INTEGER_ARRAY.
# The function accepts following parameters:
#  1. LONG_INTEGER_ARRAY a
#  2. LONG_INTEGER_ARRAY queries
#

def solve(a, queries):
    # Normalisation ends at the gcd of all salaries. Adding K
    # to everyone leaves differences unchanged, so with G the
    # gcd of all differences from a[0], each answer is
    # gcd(a[0] + K, G).
    differences_gcd = 0
    for value in a[1:]:
        differences_gcd = math.gcd(differences_gcd, value - a[0])
    return [math.gcd(a[0] + k, differences_gcd) for k in queries]


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    nq = input().split()

    n = int(nq[0])

    q = int(nq[1])

    a = list(map(int, input().rstrip().split()))

    queries = []

    for _ in range(q):
        queries_item = int(input())
        queries.append(queries_item)

    result = solve(a, queries)

    fptr.write('\n'.join(map(str, result)))
    fptr.write('\n')

    fptr.close()
