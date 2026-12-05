import sys


def small_binom(n, k, fact, inv_fact, p):
    if k < 0 or k > n:
        return 0
    return fact[n] * inv_fact[k] % p * inv_fact[n - k] % p


def lucas_binom(n, k, fact, inv_fact, p):
    # C(n, k) mod prime p via Lucas' theorem.
    result = 1
    while n > 0 or k > 0:
        n_digit = n % p
        k_digit = k % p
        if k_digit > n_digit:
            return 0
        result = result * small_binom(n_digit, k_digit,
                                      fact, inv_fact, p) % p
        n //= p
        k //= p
    return result


def solve_cases(cases):
    # Ways = sum_{L=K}^{N} C(L, K) = C(N+1, K+1) (hockey-stick).
    answers = [0] * len(cases)
    by_prime = {}
    for index, (n, k, p) in enumerate(cases):
        by_prime.setdefault(p, []).append(index)
    for p, indices in by_prime.items():
        fact = [1] * p
        for i in range(1, p):
            fact[i] = fact[i - 1] * i % p
        inv_fact = [1] * p
        if p > 1:
            inv_fact[p - 1] = pow(fact[p - 1], p - 2, p)
            for i in range(p - 1, 0, -1):
                inv_fact[i - 1] = inv_fact[i] * i % p
        for index in indices:
            n, k, _ = cases[index]
            answers[index] = lucas_binom(n + 1, k + 1,
                                         fact, inv_fact, p)
    return answers


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    cases = []
    pos = 1
    for _ in range(t):
        cases.append((data[pos], data[pos + 1], data[pos + 2]))
        pos += 3
    out = [str(value) for value in solve_cases(cases)]
    sys.stdout.write('\n'.join(out))


if __name__ == '__main__':
    main()
