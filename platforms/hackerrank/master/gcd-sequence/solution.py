import sys

MOD = 1000000007


def mobius_prefix(limit):
    mu = [0] * (limit + 1)
    mu[1] = 1
    primes = []
    is_composite = [False] * (limit + 1)
    for i in range(2, limit + 1):
        if not is_composite[i]:
            primes.append(i)
            mu[i] = -1
        for p in primes:
            if i * p > limit:
                break
            is_composite[i * p] = True
            if i % p == 0:
                mu[i * p] = 0
                break
            mu[i * p] = -mu[i]
    prefix = [0] * (limit + 1)
    for i in range(1, limit + 1):
        prefix[i] = prefix[i - 1] + mu[i]
    return prefix


def build_factorials(limit):
    fact = [1] * (limit + 1)
    for i in range(1, limit + 1):
        fact[i] = fact[i - 1] * i % MOD
    inv_fact = [1] * (limit + 1)
    inv_fact[limit] = pow(fact[limit], MOD - 2, MOD)
    for i in range(limit, 0, -1):
        inv_fact[i - 1] = inv_fact[i] * i % MOD
    return fact, inv_fact


def binom(n, k, fact, inv_fact):
    if k < 0 or k > n:
        return 0
    return fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD


def solve(n, k, mu_prefix, fact, inv_fact):
    # Sequences with all entries divisible by d: C(n//d + k - 1, k).
    # Mobius inversion picks out those with gcd exactly 1.
    answer = 0
    d = 1
    while d <= n:
        q = n // d
        r = n // q
        coeff = mu_prefix[r] - mu_prefix[d - 1]
        answer += coeff * binom(q + k - 1, k, fact, inv_fact)
        d = r + 1
    return answer % MOD


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    cases = []
    pos = 1
    max_n = 0
    max_k = 0
    for _ in range(t):
        n, k = data[pos], data[pos + 1]
        pos += 2
        cases.append((n, k))
        max_n = max(max_n, n)
        max_k = max(max_k, k)
    mu_prefix = mobius_prefix(max_n)
    fact, inv_fact = build_factorials(max_n + max_k)
    out = [str(solve(n, k, mu_prefix, fact, inv_fact)) for n, k in cases]
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
