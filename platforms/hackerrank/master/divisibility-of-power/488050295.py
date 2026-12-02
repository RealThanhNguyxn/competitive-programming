#!/bin/python3

import os
import sys


def exponent_needed(base, x):
    # Smallest E with x dividing base**E, or -1 when some prime
    # factor of x does not divide base. E never exceeds 53 because
    # x <= 10**16 < 2**54. The predicate is monotone in E, so a
    # binary search over modular powers finds it.
    if pow(base, 53, x) != 0:
        return -1
    lo, hi = 1, 53
    while lo < hi:
        mid = (lo + hi) // 2
        if pow(base, mid, x) == 0:
            hi = mid
        else:
            lo = mid + 1
    return lo


def tower_capped(a, l, r, cap):
    # min(find(l, r), cap), where find is the power tower
    # a[l] ** a[l+1] ** ... ** a[r]. The cap shrinks quickly down
    # the tower, so the recursion stays only a few levels deep.
    if cap <= 1:
        if l > r:
            return cap
        return 0 if a[l] == 0 else cap
    if l > r:
        return 1
    value = a[l]
    if value == 0:
        # The exponent below is positive (no two consecutive zeros),
        # so the tower value is 0.
        return 0
    if value == 1:
        return 1
    exponent_for_cap = 1
    power = value
    while power < cap:
        power *= value
        exponent_for_cap += 1
    exponent = tower_capped(a, l + 1, r, exponent_for_cap)
    result = 1
    for _ in range(exponent):
        result *= value
        if result >= cap:
            return cap
    return result


def divides(a, i, j, x, cache):
    if x == 1:
        return True
    base = a[i]
    if base == 0:
        # The tower value is 0, which every x divides.
        return True
    if base == 1:
        return False
    key = (base, x)
    needed = cache.get(key)
    if needed is None:
        needed = exponent_needed(base, x)
        cache[key] = needed
    if needed < 0:
        return False
    return tower_capped(a, i + 1, j, needed) >= needed


# Complete the solve function below.
def solve(a, queries):
    cache = {}
    results = []
    for i, j, x in queries:
        if divides(a, i - 1, j - 1, x, cache):
            results.append('Yes')
        else:
            results.append('No')
    return results


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    a_count = int(input())

    a = list(map(int, input().rstrip().split()))

    q = int(input())

    queries = []

    for _ in range(q):
        queries.append(list(map(int, input().rstrip().split())))

    result = solve(a, queries)

    fptr.write('\n'.join(result))
    fptr.write('\n')

    fptr.close()
