#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'primeCount' function below.
#
# The function is expected to return an INTEGER.
# The function accepts LONG_INTEGER n as parameter.
#

# Products of the first k primes (primorials) up to 10^18.
PRIMORIALS = [2, 6, 30, 210, 2310, 30030, 510510, 9699690,
              223092870, 6469693230, 200560490130, 7420738134810,
              304250263527210, 13082761331670030,
              614889782588491410]


def primeCount(n):
    # The smallest number with k distinct prime factors is the
    # product of the first k primes.
    count = 0
    for primorial in PRIMORIALS:
        if primorial > n:
            break
        count += 1
    return count


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    q = int(input().strip())

    for q_itr in range(q):
        n = int(input().strip())

        result = primeCount(n)

        fptr.write(str(result) + '\n')

    fptr.close()
