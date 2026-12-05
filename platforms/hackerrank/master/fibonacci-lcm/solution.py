import sys
from itertools import product as cartesian_product

MOD = 10 ** 9 + 7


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


PRIMES = small_primes(40000)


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


def rank_of_apparition():
    # Smallest z > 0 with F_z == 0 (mod MOD). Since (5 / MOD) = -1,
    # z divides MOD + 1.
    z = MOD + 1
    for q in factorize(z):
        while z % q == 0 and fibonacci_pair(z // q)[0] == 0:
            z //= q
    return z


def divisors_with_factors(factors):
    # All (divisor, exponent-dict) pairs for the given factorization.
    primes = sorted(factors)
    ranges = [range(factors[p] + 1) for p in primes]
    result = []
    for exponents in cartesian_product(*ranges):
        value = 1
        sub_factors = {}
        for p, e in zip(primes, exponents):
            if e:
                value *= p ** e
                sub_factors[p] = e
        result.append((value, sub_factors))
    return result


def fibonacci_lcm(values):
    # If MOD divides some F_{a_i} the lcm is 0 modulo MOD.
    z = rank_of_apparition()
    if any(value % z == 0 for value in values):
        return 0
    # lcm of Fibonacci numbers is the product of the primitive
    # parts Psi_d over all d dividing some a_i, where
    # F_d = prod_{e | d} Psi_e.
    divisor_factors = {}
    for value in values:
        for d, sub_factors in divisors_with_factors(factorize(value)):
            divisor_factors[d] = sub_factors
    psi = {}
    psi_inverse = {}
    answer = 1
    for d in sorted(divisor_factors):
        value = fibonacci_pair(d)[0]
        for e, _ in divisors_with_factors(divisor_factors[d]):
            if e < d:
                value = value * psi_inverse[e] % MOD
        psi[d] = value
        psi_inverse[d] = pow(value, MOD - 2, MOD)
        answer = answer * value % MOD
    return answer


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    values = data[1:1 + data[0]]
    print(fibonacci_lcm(values))


if __name__ == '__main__':
    main()
