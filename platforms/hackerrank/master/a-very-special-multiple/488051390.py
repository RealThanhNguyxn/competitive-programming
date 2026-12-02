#!/bin/python3

import math
import os
import random
import re
import sys


def small_primes(limit):
    is_prime = bytearray(b'\x01') * (limit + 1)
    is_prime[0:2] = b'\x00\x00'
    for i in range(2, int(limit ** 0.5) + 1):
        if is_prime[i]:
            step = i
            start = i * i
            is_prime[start:limit + 1:step] = (
                b'\x00' * ((limit - start) // step + 1))
    return [i for i in range(limit + 1) if is_prime[i]]


PRIMES = small_primes(400000)


def factorize(n):
    factors = {}
    for p in PRIMES:
        if p * p > n:
            break
        while n % p == 0:
            factors[p] = factors.get(p, 0) + 1
            n //= p
    if n > 1:
        factors[n] = factors.get(n, 0) + 1
    return factors


def order_of_ten(modulus):
    # Multiplicative order of 10 modulo `modulus` (coprime to 10).
    phi = modulus
    for p in factorize(modulus):
        phi -= phi // p
    order = phi
    for q in factorize(phi):
        while order % q == 0 and pow(10, order // q, modulus) == 1:
            order //= q
    return order


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts LONG_INTEGER x as parameter.
#

def solve(x):
    # The multiple is 4 * R_a * 10^b with R_a = (10^a - 1) / 9.
    # Writing x = 2^u * 5^v * x' with x' coprime to 10, the zeros
    # must cover 5^v and (with the leading 4) 2^u, giving
    # b = max(v, u - 2, 0); the fours need x' | R_a, i.e.
    # a = order of 10 modulo 9x'.
    u = 0
    while x % 2 == 0:
        x //= 2
        u += 1
    v = 0
    while x % 5 == 0:
        x //= 5
        v += 1
    a = order_of_ten(9 * x)
    b = max(v, u - 2, 0)
    return 2 * a + b


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        x = int(input().strip())

        result = solve(x)

        fptr.write(str(result) + '\n')

    fptr.close()
