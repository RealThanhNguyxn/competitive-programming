import sys
from array import array


def small_primes(limit):
    sieve = bytearray(b'\x01') * (limit + 1)
    sieve[0:2] = b'\x00\x00'
    for i in range(2, int(limit ** 0.5) + 1):
        if sieve[i]:
            sieve[i * i::i] = b'\x00' * ((limit - i * i) // i + 1)
    return [i for i in range(2, limit + 1) if sieve[i]]


def build_spf(limit):
    # Smallest prime factor for every value up to limit, built by
    # overwriting multiples in decreasing prime order.
    spf = array('i', range(limit + 1))
    for p in reversed(small_primes(int(limit ** 0.5) + 1)):
        start = p * p
        count = (limit - start) // p + 1
        spf[start::p] = array('i', [p]) * count
    return spf


def odd_primes(x, spf, cache):
    # Primes dividing x to an odd power (its squarefree kernel).
    if x in cache:
        return cache[x]
    result = []
    n = x
    while n > 1:
        p = spf[n]
        odd = False
        while n % p == 0:
            n //= p
            odd = not odd
        if odd:
            result.append(p)
    result = tuple(result)
    cache[x] = result
    return result


def solve_case(values, spf, cache):
    # The conjugates of sum sqrt(A_i) flip signs of sqrt(p); the
    # number of distinct conjugates is 2^rank, where rank is the
    # GF(2)-rank of the prime-incidence vectors of the distinct
    # squarefree kernels greater than 1.
    vectors = []
    seen = set()
    prime_index = {}
    for a in values:
        primes = odd_primes(a, spf, cache)
        if not primes or primes in seen:
            continue
        seen.add(primes)
        mask = 0
        for p in primes:
            idx = prime_index.get(p)
            if idx is None:
                idx = len(prime_index)
                prime_index[p] = idx
            mask |= 1 << idx
        vectors.append(mask)
    basis = {}
    rank = 0
    for v in vectors:
        while v:
            bit = v.bit_length() - 1
            if bit in basis:
                v ^= basis[bit]
            else:
                basis[bit] = v
                rank += 1
                break
    return 1 << rank


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    cases = []
    pos = 1
    max_a = 0
    for _ in range(t):
        n = data[pos]
        pos += 1
        values = data[pos:pos + n]
        pos += n
        cases.append(values)
        if values:
            max_a = max(max_a, max(values))
    spf = build_spf(max(2, max_a))
    cache = {}
    out = [str(solve_case(values, spf, cache)) for values in cases]
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
