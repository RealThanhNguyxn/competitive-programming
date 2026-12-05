import sys
from math import gcd
from itertools import product as cartesian_product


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


PRIMES = small_primes(3200000)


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


def count_unique_divisors(nums, f):
    # A divisor d of f also divides some unfriendly number u
    # exactly when d divides gcd(u, f). Collect those gcds, then
    # mark every divisor of f that divides one of them, walking
    # the divisor lattice from large to small.
    gcd_values = {gcd(u, f) for u in nums}
    factors = factorize(f)
    primes = sorted(factors)
    max_exponents = [factors[p] for p in primes]
    divisors = []
    for exponents in cartesian_product(
            *[range(e + 1) for e in max_exponents]):
        value = 1
        for p, e in zip(primes, exponents):
            value *= p ** e
        divisors.append((value, exponents))
    divisors.sort(key=lambda item: -item[0])
    shared = {}
    for value, exponents in divisors:
        is_shared = value in gcd_values
        if not is_shared:
            for idx, p in enumerate(primes):
                if exponents[idx] < max_exponents[idx] and shared[value * p]:
                    is_shared = True
                    break
        shared[value] = is_shared
    return sum(1 for value, _ in divisors if not shared[value])


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, f = data[0], data[1]
    nums = data[2:2 + n]
    print(count_unique_divisors(nums, f))


if __name__ == '__main__':
    main()
