import sys
from math import gcd


def left_stats(a, b):
    # Distinct products x*y (1 <= x <= a, 1 <= y <= b): union over x
    # of the multiples of x up to b*x. Inclusion-exclusion over
    # subsets grouped by their minimum and lcm.
    total_count = 0
    total_sum = 0
    for minimum in range(1, a + 1):
        dp = {minimum: -1}
        for x in range(minimum + 1, a + 1):
            for lcm_value, coeff in list(dp.items()):
                new_lcm = lcm_value // gcd(lcm_value, x) * x
                dp[new_lcm] = dp.get(new_lcm, 0) - coeff
        bound = b * minimum
        for lcm_value, coeff in dp.items():
            t = bound // lcm_value
            if t:
                total_count -= coeff * t
                total_sum -= coeff * (lcm_value * t * (t + 1) // 2)
    return total_count, total_sum


def right_stats(a, b):
    # Distinct xor values x^y (1 <= x <= a, 1 <= y <= b). Since
    # x < 32, xor only changes the low five bits of y, so split y
    # into blocks of 32: in a full block every residue 0..31 of
    # x^y occurs, and only the first and last blocks need a
    # direct enumeration.
    if b < 32:
        values = {x ^ y for x in range(1, a + 1)
                  for y in range(1, b + 1)}
        return len(values), sum(values)
    high_max = b >> 5
    # Block 0: y in 1..31.
    first = {x ^ low for x in range(1, a + 1) for low in range(1, 32)}
    count = len(first)
    total = sum(first)
    # Full blocks 1..high_max-1 contribute all residues 0..31.
    full_blocks = high_max - 1
    if full_blocks > 0:
        count += 32 * full_blocks
        total += (1024 * full_blocks * (full_blocks + 1) // 2
                  + 496 * full_blocks)
    # Last block: lows 0..b - 32*high_max.
    last_low = b - 32 * high_max
    last = {x ^ low for x in range(1, a + 1)
            for low in range(last_low + 1)}
    count += len(last)
    total += 32 * high_max * len(last) + sum(last)
    return count, total


def hackerrank_sum(a, b):
    # Every left value combines with every right value, and the
    # right part is zero-padded to len(B) + 1 digits.
    left_count, left_sum = left_stats(a, b)
    right_count, right_sum = right_stats(a, b)
    scale = 10 ** (len(str(b)) + 1)
    return right_count * scale * left_sum + left_count * right_sum


def main():
    data = list(map(int, sys.stdin.read().split()))
    if len(data) < 2:
        return
    a, b = data[0], data[1]
    print(hackerrank_sum(a, b))


if __name__ == '__main__':
    main()
