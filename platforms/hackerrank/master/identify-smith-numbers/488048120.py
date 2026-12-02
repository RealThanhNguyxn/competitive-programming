#!/bin/python3

import math
import os
import random
import re
import sys


def digit_sum(n):
    return sum(int(digit) for digit in str(n))


def prime_factor_digit_sum(n):
    # Sum of the digits of the prime factors of n, counted
    # with multiplicity; also report whether n is prime.
    total = 0
    factor_count = 0
    divisor = 2
    while divisor * divisor <= n:
        while n % divisor == 0:
            total += digit_sum(divisor)
            factor_count += 1
            n //= divisor
        divisor += 1 if divisor == 2 else 2
    if n > 1:
        total += digit_sum(n)
        factor_count += 1
    return total, factor_count


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER n as parameter.
#

def solve(n):
    if n < 4:
        return 0
    factor_digit_sum, factor_count = prime_factor_digit_sum(n)
    if factor_count < 2:
        return 0  # n is prime, and Smith numbers are composite
    return 1 if digit_sum(n) == factor_digit_sum else 0


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    n = int(input().strip())

    result = solve(n)

    fptr.write(str(result) + '\n')

    fptr.close()
