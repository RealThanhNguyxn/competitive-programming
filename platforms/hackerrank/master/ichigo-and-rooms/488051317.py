import sys
from math import gcd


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


PRIMES = small_primes(50000)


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


def multiplicative_order_of_two(modulus):
    # Smallest t >= 1 with 2**t == 1 (mod modulus); modulus is odd.
    phi = modulus
    for p in factorize(modulus):
        phi -= phi // p
    order = phi
    for q in factorize(phi):
        while order % q == 0 and pow(2, order // q, modulus) == 1:
            order //= q
    return order


def unvisited_rooms(n, a):
    # Room labels evolve by x -> 2x modulo (2n + 1) in balanced
    # residues, so the visited rooms form the orbit of a under
    # multiplication by 2; its size is the order of 2 modulo
    # (2n + 1) / gcd(a, 2n + 1).
    modulus = 2 * n + 1
    reduced = modulus // gcd(a, modulus)
    visited = multiplicative_order_of_two(reduced)
    return 2 * n - visited


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    out = []
    index = 1
    for _ in range(t):
        n, a = data[index], data[index + 1]
        index += 2
        out.append(str(unvisited_rooms(n, a)))
    sys.stdout.write('\n'.join(out))


if __name__ == '__main__':
    main()
