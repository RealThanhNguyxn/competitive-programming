import os
import sys

MOD = 1000000007


def primes_upto(limit):
    sieve = bytearray(b'\x01') * (limit + 1)
    sieve[0] = 0
    if limit >= 1:
        sieve[1] = 0
    for i in range(2, int(limit ** 0.5) + 1):
        if sieve[i]:
            start = i * i
            sieve[start::i] = b'\x00' * ((limit - start) // i + 1)
    primes = []
    pos = sieve.find(1, 2)
    while pos != -1:
        primes.append(pos)
        pos = sieve.find(1, pos + 1)
    return primes


def solve(n, m):
    # Exponent of prime p in the product is
    # sum_e floor(n/p^e) * floor(m/p^e). For p^2 > min(n, m)
    # only the e=1 term survives, and consecutive primes with
    # the same (n//p, m//p) pair are grouped into one power.
    limit = min(n, m)
    if limit < 2:
        return 1
    primes = primes_upto(limit)
    answer = 1
    root = int(limit ** 0.5)
    split = 0
    for p in primes:
        if p > root:
            break
        split += 1
        exponent = 0
        power = p
        while power <= limit:
            exponent += (n // power) * (m // power)
            if power > limit // p:
                break
            power *= p
        answer = answer * pow(p, exponent % (MOD - 1), MOD) % MOD
    current_pair = None
    current_product = 1
    for p in primes[split:]:
        pair = (n // p, m // p)
        if pair != current_pair:
            if current_pair is not None:
                exponent = current_pair[0] * current_pair[1]
                answer = (answer * pow(current_product,
                                       exponent % (MOD - 1), MOD) % MOD)
            current_pair = pair
            current_product = p
        else:
            current_product = current_product * p % MOD
    if current_pair is not None:
        exponent = current_pair[0] * current_pair[1]
        answer = (answer * pow(current_product,
                               exponent % (MOD - 1), MOD) % MOD)
    return answer


def main():
    data = list(map(int, sys.stdin.read().split()))
    if len(data) < 2:
        return
    n, m = data[0], data[1]
    sys.stdout.write(str(solve(n, m)) + '\n')


if __name__ == '__main__':
    main()
