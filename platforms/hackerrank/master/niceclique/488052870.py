import sys
from math import gcd, isqrt
from random import randrange


def is_prime(n):
    if n < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29):
        if n % p == 0:
            return n == p
    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in (2, 3, 5, 7, 11, 13, 17):
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True


def pollard_rho(n):
    if n % 2 == 0:
        return 2
    while True:
        x = randrange(2, n)
        c = randrange(1, n)
        y = x
        d = 1
        while d == 1:
            x = (x * x + c) % n
            y = (y * y + c) % n
            y = (y * y + c) % n
            d = gcd(abs(x - y), n)
        if d != n:
            return d


def factorize(n, factors):
    if n == 1:
        return
    if is_prime(n):
        factors[n] = factors.get(n, 0) + 1
        return
    d = pollard_rho(n)
    factorize(d, factors)
    factorize(n // d, factors)


def type_of(d):
    # x: parity of the number of distinct prime divisors.
    # y: parity of the sum of divisors (odd iff d / 2^v2(d) is
    # a perfect square).
    factors = {}
    factorize(d, factors)
    x = len(factors) % 2
    odd_part = d
    while odd_part % 2 == 0:
        odd_part //= 2
    root = isqrt(odd_part)
    y = 1 if root * root == odd_part else 0
    return x, y


def solve(values):
    # A pair fails to be nice exactly when the two types are
    # complementary, so a clique omits one type from each
    # complementary pair {(0,0),(1,1)} and {(0,1),(1,0)}.
    counts = {(0, 0): 0, (0, 1): 0, (1, 0): 0, (1, 1): 0}
    for d in values:
        counts[type_of(d)] += 1
    return (max(counts[(0, 0)], counts[(1, 1)])
            + max(counts[(0, 1)], counts[(1, 0)]))


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n = data[0]
    values = data[1:1 + n]
    sys.stdout.write(str(solve(values)))


if __name__ == '__main__':
    main()
