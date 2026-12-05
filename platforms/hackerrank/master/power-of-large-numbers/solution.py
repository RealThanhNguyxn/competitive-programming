#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9 + 7


def string_mod(number_string, modulus):
    result = 0
    for digit in number_string:
        result = (result * 10 + int(digit)) % modulus
    return result


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. STRING a
#  2. STRING b
#

def solve(a, b):
    # Fermat's little theorem: since a is not divisible by MOD,
    # the exponent can be reduced modulo MOD - 1.
    base = string_mod(a, MOD)
    exponent = string_mod(b, MOD - 1)
    return pow(base, exponent, MOD)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        a = first_multiple_input[0]

        b = first_multiple_input[1]

        result = solve(a, b)

        fptr.write(str(result) + '\n')

    fptr.close()
