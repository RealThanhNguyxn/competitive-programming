import sys
from math import gcd

MOD = 10 ** 9 + 7
# Deterministic Miller-Rabin bases, valid far beyond 10**18.
MR_BASES = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)


def is_prime(n):
    if n < 2:
        return False
    for p in MR_BASES:
        if n % p == 0:
            return n == p
    d = n - 1
    r = 0
    while d % 2 == 0:
        d //= 2
        r += 1
    for a in MR_BASES:
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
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
    c = 1
    while True:
        x = 2
        y = 2
        d = 1
        while d == 1:
            x = (x * x + c) % n
            y = (y * y + c) % n
            y = (y * y + c) % n
            d = gcd(abs(x - y), n)
        if d != n:
            return d
        c += 1


def factor_exponents(n, out):
    if n == 1:
        return
    if is_prime(n):
        out[n] = out.get(n, 0) + 1
        return
    d = pollard_rho(n)
    factor_exponents(d, out)
    factor_exponents(n // d, out)


def weighted_fibonacci(e, n):
    # F_0 = 1, F_1 = 1 + e, F_k = F_{k-1} + e * F_{k-2} (mod MOD),
    # computed by binary exponentiation of [[1, e], [1, 0]].
    # Result matrix power applied to [F_1, F_0] = [1 + e, 1].
    a00, a01, a10, a11 = 1, 0, 0, 1
    b00, b01, b10, b11 = 1, e % MOD, 1, 0
    power = n
    while power > 0:
        if power & 1:
            a00, a01, a10, a11 = (
                (a00 * b00 + a01 * b10) % MOD,
                (a00 * b01 + a01 * b11) % MOD,
                (a10 * b00 + a11 * b10) % MOD,
                (a10 * b01 + a11 * b11) % MOD,
            )
        b00, b01, b10, b11 = (
            (b00 * b00 + b01 * b10) % MOD,
            (b00 * b01 + b01 * b11) % MOD,
            (b10 * b00 + b11 * b10) % MOD,
            (b10 * b01 + b11 * b11) % MOD,
        )
        power >>= 1
    return (a10 * (1 + e) + a11) % MOD


def count_arrays(n, m):
    # For each prime p^e dividing m, the exponents of p across the
    # array form a binary presence pattern with no adjacent ones;
    # a present prime contributes e exponent choices. Primes are
    # independent, so the total count is the product over primes
    # of F_n(e).
    exponents = {}
    factor_exponents(m, exponents)
    result = 1
    for e in exponents.values():
        result = result * weighted_fibonacci(e, n) % MOD
    return result


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    q = data[0]
    out = []
    index = 1
    for _ in range(q):
        n, m = data[index], data[index + 1]
        index += 2
        out.append(str(count_arrays(n, m)))
    sys.stdout.write('\n'.join(out))


if __name__ == '__main__':
    main()
