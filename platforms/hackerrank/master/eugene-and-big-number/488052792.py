import sys


def geometric_series(r, k, m):
    # Returns (r^k mod m, sum_{i=0}^{k-1} r^i mod m).
    if k == 0:
        return (1 % m, 0)
    if k % 2 == 0:
        rk, sk = geometric_series(r, k // 2, m)
        return (rk * rk % m, sk * (1 + rk) % m)
    rk, sk = geometric_series(r, k - 1, m)
    return (rk * r % m, (sk + rk) % m)


def solve(a, n, m):
    # X is A written n times: X = A * (r^(n-1) + ... + r + 1)
    # with r = 10^(number of digits of A).
    if m == 1:
        return 0
    digits = len(str(a))
    r = pow(10, digits, m)
    _, series_sum = geometric_series(r, n, m)
    return (a % m) * series_sum % m


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    out = []
    pos = 1
    for _ in range(t):
        a, n, m = data[pos], data[pos + 1], data[pos + 2]
        pos += 3
        out.append(str(solve(a, n, m)))
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
