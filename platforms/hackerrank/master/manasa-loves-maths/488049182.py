#!/bin/python3

import math
import os
import random
import re
import sys
from collections import Counter
from itertools import permutations


#
# Complete the 'solve' function below.
#
# The function is expected to return a STRING.
# The function accepts STRING n as parameter.
#

def solve(n):
    if len(n) < 3:
        for permutation in set(permutations(n)):
            if int(''.join(permutation)) % 8 == 0:
                return 'YES'
        return 'NO'
    # Divisibility by 8 depends only on the last three digits,
    # so check whether some multiple of 8 can be formed from
    # the available digits to place at the end.
    digit_counts = Counter(n)
    for multiple in range(0, 1000, 8):
        suffix = '{:03d}'.format(multiple)
        if all(digit_counts[digit] >= suffix.count(digit)
               for digit in set(suffix)):
            return 'YES'
    return 'NO'


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = input()

        result = solve(n)

        fptr.write(result + '\n')

    fptr.close()
