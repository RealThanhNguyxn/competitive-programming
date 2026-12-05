import sys
from math import gcd


def sieve_primes(limit):
    sieve = bytearray(b'\x01') * (limit + 1)
    sieve[0:2] = b'\x00\x00'
    for i in range(2, int(limit ** 0.5) + 1):
        if sieve[i]:
            sieve[i * i::i] = b'\x00' * ((limit - i * i) // i + 1)
    return [i for i in range(2, limit + 1) if sieve[i]]


PRIMES = sieve_primes(10000)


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


def tonelli(n, p):
    # Square root of n modulo odd prime p, assuming it exists.
    if p % 4 == 3:
        return pow(n, (p + 1) // 4, p)
    q = p - 1
    s = 0
    while q % 2 == 0:
        q //= 2
        s += 1
    z = 2
    while pow(z, (p - 1) // 2, p) != p - 1:
        z += 1
    c = pow(z, q, p)
    x = pow(n, (q + 1) // 2, p)
    t = pow(n, q, p)
    m = s
    while t != 1:
        i = 1
        t2 = t * t % p
        while t2 != 1:
            t2 = t2 * t2 % p
            i += 1
        b = pow(c, 1 << (m - i - 1), p)
        x = x * b % p
        c = b * b % p
        t = t * c % p
        m = i
    return x


def pair_pow(x, y, k, mod):
    # (x + y*sqrt(5))^k in (Z/modZ)[sqrt(5)].
    rx, ry = 1 % mod, 0
    bx, by = x % mod, y % mod
    while k:
        if k & 1:
            rx, ry = (rx * bx + 5 * ry * by) % mod, (rx * by + ry * bx) % mod
        bx, by = (bx * bx + 5 * by * by) % mod, (2 * bx * by) % mod
        k >>= 1
    return rx, ry


def order_in_fp(x, p):
    order = p - 1
    for prime in factorize(p - 1):
        while order % prime == 0 and pow(x, order // prime, p) == 1:
            order //= prime
    return order


def order_mod_prime(a, b, p):
    # Multiplicative order of a + b*sqrt(5) modulo prime p.
    if p == 2:
        return 1 if b % 2 == 0 else 2
    if p == 5:
        order_a = order_in_fp(a % 5, 5)
        return order_a if b % 5 == 0 else 5 * order_a
    if p % 5 in (1, 4):
        # 5 is a quadratic residue: the ring splits as Fp x Fp.
        r = tonelli(5, p)
        u = (a + b * r) % p
        v = (a - b * r) % p
        ou = order_in_fp(u, p)
        ov = order_in_fp(v, p)
        return ou // gcd(ou, ov) * ov
    # The ring is GF(p^2); order divides p^2 - 1.
    order = p * p - 1
    factors = factorize(p - 1)
    for prime, exp in factorize(p + 1).items():
        factors[prime] = factors.get(prime, 0) + exp
    for prime in factors:
        while order % prime == 0 and \
                pair_pow(a, b, order // prime, p) == (1, 0):
            order //= prime
    return order


def period(a, b, m):
    # a + b*sqrt(5) is a unit iff its norm a^2 - 5*b^2 is coprime
    # to m; then the order mod m is the lcm of prime-power orders.
    if gcd(a * a - 5 * b * b, m) != 1:
        return -1
    answer = 1
    for p, e in factorize(m).items():
        order = order_mod_prime(a, b, p)
        modulus = p
        for _ in range(e - 1):
            modulus *= p
            if pair_pow(a, b, order, modulus) != (1, 0):
                order *= p
        answer = answer // gcd(answer, order) * order
    return answer


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    out = []
    pos = 1
    for _ in range(t):
        a, b, m = data[pos], data[pos + 1], data[pos + 2]
        pos += 3
        out.append(str(period(a, b, m)))
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
