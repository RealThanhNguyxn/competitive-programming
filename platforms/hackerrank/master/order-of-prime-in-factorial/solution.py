import sys


def count_digit_sum_zero(p, x):
    # Count of n in [0, x] whose base-p digit sum is 0 mod p.
    # A block of free base-p digits has uniformly distributed
    # digit sums mod p, which makes this an O(digits) count.
    if x < 0:
        return 0
    x0 = x % p
    total = 0
    digit_sum = 0
    power = 1
    n = x
    index = 0
    while n:
        digit = n % p
        digit_sum += digit
        if index >= 1:
            total += digit * power
            power *= p
        n //= p
        index += 1
    prefix = digit_sum - x0
    d_star = (-prefix) % p
    if d_star <= x0:
        total += 1
    return total


def solve(p, l):
    # p divides ord_p(n!) iff n == s_p(n) (mod p), i.e. iff the
    # base-p digit sum of floor(n / p) is 0 mod p.
    high_max = l // p
    remainder = l % p
    result = p * count_digit_sum_zero(p, high_max - 1)
    digit_sum = 0
    n = high_max
    while n:
        digit_sum += n % p
        n //= p
    if digit_sum % p == 0:
        result += remainder + 1
    return result - 1  # exclude n = 0


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    out = []
    pos = 1
    for _ in range(t):
        p, l = data[pos], data[pos + 1]
        pos += 2
        out.append(str(solve(p, l)))
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
