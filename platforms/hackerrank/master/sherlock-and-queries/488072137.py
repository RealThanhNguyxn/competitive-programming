#!/bin/python3

import os
import sys

MOD = 1000000007

#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER_ARRAY.
# The function accepts following parameters:
#  1. INTEGER_ARRAY A
#  2. INTEGER_ARRAY B
#  3. INTEGER_ARRAY C
#

def solve(A, B, C):
    # Combine multipliers sharing the same B value, then apply each
    # combined multiplier to its multiples once.
    n = len(A)
    multiplier = {}
    for b, c in zip(B, C):
        multiplier[b] = multiplier.get(b, 1) * c % MOD
    result = [a % MOD for a in A]
    for b, m in multiplier.items():
        if m == 1:
            continue
        for j in range(b, n + 1, b):
            result[j - 1] = result[j - 1] * m % MOD
    return result

if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    n = int(first_multiple_input[0])

    m = int(first_multiple_input[1])

    A = list(map(int, input().rstrip().split()))

    B = list(map(int, input().rstrip().split()))

    C = list(map(int, input().rstrip().split()))

    result = solve(A, B, C)

    fptr.write(' '.join(map(str, result)))
    fptr.write('\n')

    fptr.close()
