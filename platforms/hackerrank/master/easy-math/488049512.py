#!/bin/python3

import math
import os
import random
import re
import sys


def factorize(n):
    factors = {}
    divisor = 2
    while divisor * divisor <= n:
        while n % divisor == 0:
            factors[divisor] = factors.get(divisor, 0) + 1
            n //= divisor
        divisor += 1 if divisor == 2 else 2
    if n > 1:
        factors[n] = factors.get(n, 0) + 1
    return factors


def multiplicative_order(base, modulus):
    # Smallest k >= 1 with base^k = 1 (mod modulus), found by
    # reducing phi(modulus) over its prime factors.
    phi = modulus
    for prime in factorize(modulus):
        phi = phi // prime * (prime - 1)
    order = phi
    for prime in factorize(phi):
        while order % prime == 0 and pow(base, order // prime,
                                          modulus) == 1:
            order //= prime
    return order


ORDER_CACHE = {}


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER x as parameter.
#

def solve(x):
    # The multiple is R_a * 10^b with R_a = 444...4 (a fours).
    # Writing x = 2^i * 5^j * x' with x' coprime to 10, the
    # zeros must supply b >= max(i - 2, j, 0) (R_a has exactly
    # two factors of 2 and none of 5), and the repunit part
    # needs x' | R_a, i.e. 10^a = 1 (mod 9x'). The smallest
    # multiple uses the least such a and b.
    i = 0
    while x % 2 == 0:
        x //= 2
        i += 1
    j = 0
    while x % 5 == 0:
        x //= 5
        j += 1
    b = max(i - 2, j, 0)
    if x not in ORDER_CACHE:
        ORDER_CACHE[x] = multiplicative_order(10, 9 * x)
    a = ORDER_CACHE[x]
    return 2 * a + b


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        x = int(input().strip())

        result = solve(x)

        fptr.write(str(result) + '\n')

    fptr.close()
