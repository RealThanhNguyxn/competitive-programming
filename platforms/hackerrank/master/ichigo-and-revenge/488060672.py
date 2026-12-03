import sys

MOD = 1_000_000_007


def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    test_count = data[0]
    cases = []
    max_n = 0
    pos = 1
    for _ in range(test_count):
        u, v, k, p = data[pos:pos + 4]
        pos += 4
        cases.append((u, v, k, p))
        max_n = max(max_n, u * p)

    factorial = [1] * (max_n + 1)
    for i in range(1, max_n + 1):
        factorial[i] = factorial[i - 1] * i % MOD
    inv_factorial = [1] * (max_n + 1)
    inv_factorial[max_n] = pow(factorial[max_n], MOD - 2, MOD)
    for i in range(max_n, 0, -1):
        inv_factorial[i - 1] = inv_factorial[i] * i % MOD

    def choose(n, r):
        if r < 0 or r > n:
            return 0
        return factorial[n] * inv_factorial[r] % MOD * inv_factorial[n - r] % MOD

    answers = []
    for u, v, k, p in cases:
        # Roots-of-unity filter: for j != 0 the inner product over one full
        # period is 1 + x^P, so each non-trivial term contributes C(U, V).
        total = choose(u * p, v * p)
        period = choose(u, v)
        if k == 0:
            numerator = (total + (p - 1) * period) % MOD
        else:
            numerator = (total - period) % MOD
        answers.append(str(numerator * pow(p, MOD - 2, MOD) % MOD))
    sys.stdout.write("\n".join(answers))


if __name__ == "__main__":
    solve()
