import sys
from array import array

MOD = 1000000007


def build_inverses(limit):
    inv = array('i', [0]) * (limit + 1)
    if limit >= 1:
        inv[1] = 1
        for i in range(2, limit + 1):
            inv[i] = MOD - (MOD // i) * inv[MOD % i] % MOD
    return inv


def infected_count(n, t, inv):
    # Infected processors form the L1 ball of radius t:
    # sum_k C(n, k) * C(t, k) * 2^k, summed by recurrence.
    limit = n if n < t else t
    term = 1
    total = 1
    t_mod = t % MOD
    for k in range(limit):
        inv_k1 = inv[k + 1]
        term = term * (2 * (n - k)) % MOD
        term = term * t_mod % MOD
        term = term * inv_k1 % MOD * inv_k1 % MOD
        total += term
        t_mod -= 1
        if t_mod < 0:
            t_mod += MOD
    return total % MOD


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    q = data[0]
    cases = []
    pos = 1
    max_limit = 0
    for _ in range(q):
        n, t = data[pos], data[pos + 1]
        pos += 2
        cases.append((n, t))
        max_limit = max(max_limit, min(n, t))
    inv = build_inverses(max_limit + 1)
    out = [str(infected_count(n, t, inv)) for n, t in cases]
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
