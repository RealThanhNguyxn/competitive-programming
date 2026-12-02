#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'divisors' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER n as parameter.
#

def count_divisors(m):
    count = 1
    factor = 2
    while factor * factor <= m:
        exponent = 0
        while m % factor == 0:
            m //= factor
            exponent += 1
        count *= exponent + 1
        factor += 1 if factor == 2 else 2
    if m > 1:
        count *= 2
    return count


def divisors(n):
    # Write n = 2^a * m with m odd. Each odd divisor of m can
    # pair with 2^1 .. 2^a, giving a * d(m) even divisors.
    power_of_two = 0
    while n % 2 == 0:
        n //= 2
        power_of_two += 1
    return power_of_two * count_divisors(n)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = divisors(n)

        fptr.write(str(result) + '\n')

    fptr.close()
