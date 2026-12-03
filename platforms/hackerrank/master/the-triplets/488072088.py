#!/bin/python3

import math
import os
import sys

MOD = 1000000007

def recover_triplet(p2, p3, p4):
    # s = a + b + c satisfies s^4 - 6 p2 s^2 + 8 p3 s + 3 p2^2 - 6 p4 = 0.
    # On [sqrt(p2), sqrt(3 p2)] this quartic is convex, so binary search
    # on its derivative locates the minimum, then on the quartic itself.
    lo = math.isqrt(p2)
    if lo * lo < p2:
        lo += 1
    hi = math.isqrt(3 * p2)

    def derivative(s):
        return s ** 3 - 3 * p2 * s + 2 * p3

    left, right = lo, hi
    while left < right:
        mid = (left + right) // 2
        if derivative(mid) >= 0:
            right = mid
        else:
            left = mid + 1
    s_star = left

    def quartic(s):
        return s ** 4 - 6 * p2 * s * s + 8 * p3 * s + 3 * p2 * p2 - 6 * p4

    left, right = s_star, hi
    while left < right:
        mid = (left + right) // 2
        if quartic(mid) >= 0:
            right = mid
        else:
            left = mid + 1
    e1 = left
    e2 = (e1 * e1 - p2) // 2
    e3 = (2 * p3 + e1 ** 3 - 3 * e1 * p2) // 6

    # a is the smallest root of x^3 - e1 x^2 + e2 x - e3; the cubic is
    # increasing up to its first critical point, which lies below b.
    crit = (e1 - math.isqrt(e1 * e1 - 3 * e2)) // 3

    def cubic(x):
        return x ** 3 - e1 * x * x + e2 * x - e3

    left, right = 1, crit
    while left < right:
        mid = (left + right) // 2
        if cubic(mid) >= 0:
            right = mid
        else:
            left = mid + 1
    a = left
    pair_sum = e1 - a
    pair_product = e3 // a
    diff = math.isqrt(pair_sum * pair_sum - 4 * pair_product)
    b = (pair_sum - diff) // 2
    c = (pair_sum + diff) // 2
    return a, b, c

def geometric_sum(x, l, r):
    if x == 1:
        return (r - l + 1) % MOD
    return pow(x, l, MOD) * (pow(x, r - l + 1, MOD) - 1) % MOD * pow(x - 1, MOD - 2, MOD) % MOD

if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    q = int(input().strip())

    for q_itr in range(q):
        f2, f3, f4, l, r = map(int, input().rstrip().split())

        a, b, c = recover_triplet(f2, f3, f4)
        result = (geometric_sum(a, l, r) + geometric_sum(b, l, r) + geometric_sum(c, l, r)) % MOD

        fptr.write(str(result) + '\n')

    fptr.close()
