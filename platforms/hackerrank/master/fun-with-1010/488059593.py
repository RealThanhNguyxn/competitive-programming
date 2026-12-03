import sys

MOD = 2000003
INV2 = (MOD + 1) // 2
INV3 = pow(3, MOD - 2, MOD)
INV4 = INV2 * INV2 % MOD


def solve() -> None:
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    test_count = data[0]
    queries = []
    index = 1
    for _ in range(test_count):
        if index + 1 >= len(data):
            break
        queries.append((data[index] - 1, data[index + 1]))
        index += 2

    max_digit = 0
    max_high = 0
    for n, _ in queries:
        max_digit = max(max_digit, n % MOD, n // MOD)
        max_high = max(max_high, n // MOD)

    # Precompute inverses, central binomials C(2i, i), and powers of two.
    inverses = [1] * (max_digit + 2)
    central = [1] * (max_digit + 1)
    pow2 = [1] * (max_digit + 1)
    for i in range(1, max_digit + 1):
        if i >= 2:
            inverses[i] = MOD - (MOD // i) * inverses[MOD % i] % MOD
        central[i] = central[i - 1] * 2 * (2 * i - 1) % MOD * inverses[i] % MOD
        doubled = pow2[i - 1] * 2
        pow2[i] = doubled - MOD if doubled >= MOD else doubled

    # Franel numbers: sum_j C(i, j)^3, via their three-term recurrence.
    franel = [1] * (max_high + 1)
    if max_high >= 1:
        franel[1] = 2
    for i in range(1, max_high):
        coeff = (7 * i * i + 7 * i + 2) % MOD
        value = coeff * franel[i] + 8 * i * i % MOD * franel[i - 1]
        inv_next = inverses[i + 1]
        franel[i + 1] = value % MOD * inv_next % MOD * inv_next % MOD

    answers = []
    for n, m_value in queries:
        n_low = n % MOD
        n_high = n // MOD
        pow2_low = pow2[n_low]
        pow2_high = pow2[n_high]
        pow2_n = pow2_low * pow2_high % MOD
        central_low = central[n_low]
        central_high = central[n_high]

        # Power sums of binomial prefix sums for the low Lucas digit.
        low_sq = pow2_low * pow2_low % MOD
        low_cu = low_sq * pow2_low % MOD
        sum_s = (n_low + 2) * pow2_low % MOD * INV2 % MOD
        sum_s2 = ((n_low + 1) * low_sq - (n_low * low_sq + n_low * central_low) * INV2) % MOD
        sum_s3 = ((n_low + 2) * INV2 % MOD * low_cu - 3 * n_low * central_low % MOD * pow2_low % MOD * INV4) % MOD

        tail = (-1 - n_low) % MOD
        total_s = (sum_s + tail * pow2_low) % MOD
        total_s2 = (sum_s2 + tail * low_sq) % MOD
        total_s3 = (sum_s3 + tail * low_cu) % MOD
        part_s = (sum_s - pow2_low) % MOD
        part_s2 = (sum_s2 - low_sq) % MOD
        part_s3 = (sum_s3 - low_cu) % MOD

        # Full-range block sums for the high Lucas digit, minus its last term.
        high_sq = pow2_high * pow2_high % MOD
        high_cu = high_sq * pow2_high % MOD
        franel_high = franel[n_high]
        sum_b = (pow2_high - 1) % MOD
        sum_pb = ((high_sq - central_high) * INV2 - sum_b) % MOD
        sum_b2_s = (pow2_high * central_high + franel_high) * INV2 % MOD
        sum_p2b = ((high_cu - 3 * sum_b2_s + 2 * franel_high) * INV3 - sum_b * sum_b) % MOD
        sum_b2 = (central_high - 1) % MOD
        sum_pb2 = ((pow2_high * central_high - franel_high) * INV2 - sum_b) % MOD
        sum_b3 = (franel_high - 1) % MOD

        full_blocks = (
            3 * total_s % MOD * (low_sq * sum_p2b - 2 * pow2_low * sum_pb + sum_b)
            + 3 * total_s2 % MOD * (pow2_low * sum_pb2 - sum_b2)
            + total_s3 * sum_b3
        ) % MOD

        last_base = (pow2_low * sum_b - 1) % MOD
        last_block = (
            n_low * last_base % MOD * last_base % MOD * last_base
            + 3 * last_base % MOD * last_base % MOD * part_s
            + 3 * last_base % MOD * part_s2
            + part_s3
        ) % MOD

        tail_count = (m_value - n + 1) % MOD
        tail_value = (pow2_n - 1) % MOD
        answer = (full_blocks + last_block + tail_count * tail_value % MOD * tail_value % MOD * tail_value) % MOD
        answers.append(str(answer))

    sys.stdout.write("\n".join(answers))


if __name__ == "__main__":
    solve()
