#!/bin/python3

import math
import os
import random
import re
import sys


def is_prime(n):
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n % p == 0:
            return n == p
    d = n - 1
    r = 0
    while d % 2 == 0:
        d //= 2
        r += 1
    # Bases valid for all n < 2^64.
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(r - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def pollard_rho(n):
    if n % 2 == 0:
        return 2
    if n % 3 == 0:
        return 3
    while True:
        x = random.randrange(2, n)
        y = x
        c = random.randrange(1, n)
        divisor = 1
        while divisor == 1:
            x = (x * x + c) % n
            y = (y * y + c) % n
            y = (y * y + c) % n
            divisor = math.gcd(abs(x - y), n)
        if divisor != n:
            return divisor


def prime_factors(n, factors):
    if n == 1:
        return
    if is_prime(n):
        factors.append(n)
        return
    divisor = pollard_rho(n)
    prime_factors(divisor, factors)
    prime_factors(n // divisor, factors)


def stick_moves(length):
    # Breaking by prime factors from largest to smallest
    # maximises the moves: with factors q1 >= q2 >= ... >= qk
    # the total is 1 + q1 + q1*q2 + ... + q1*...*qk.
    if length == 1:
        return 1
    factors = []
    prime_factors(length, factors)
    factors.sort(reverse=True)
    moves = 1
    pieces = 1
    for prime in factors:
        pieces *= prime
        moves += pieces
    return moves


#
# Complete the 'longestSequence' function below.
#
# The function is expected to return a LONG_INTEGER.
# The function accepts LONG_INTEGER_ARRAY a as parameter.
#

def longestSequence(a):
    # Return the length of the longest possible sequence of moves.
    return sum(stick_moves(length) for length in a)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    n = int(input().strip())

    a = list(map(int, input().rstrip().split()))

    result = longestSequence(a)

    fptr.write(str(result) + '\n')

    fptr.close()
