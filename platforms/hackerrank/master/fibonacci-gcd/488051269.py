import sys
from math import gcd

MOD = 10 ** 9 + 7


def fibonacci_pair(n):
    # (F_n, F_{n+1}) modulo MOD by fast doubling, F_0 = 0, F_1 = 1.
    if n == 0:
        return 0, 1
    a, b = fibonacci_pair(n >> 1)
    c = a * ((2 * b - a) % MOD) % MOD
    d = (a * a + b * b) % MOD
    if n & 1:
        return d, (c + d) % MOD
    return c, d


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    values = data[1:1 + data[0]]
    # gcd(F_m, F_n) = F_{gcd(m, n)}, so the gcd over the whole
    # array is F_g with g the gcd of all indices.
    g = 0
    for value in values:
        g = gcd(g, value)
    print(fibonacci_pair(g)[0])


if __name__ == '__main__':
    main()
