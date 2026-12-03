import sys

MOD = 1000000007
INV4 = pow(4, MOD - 2, MOD)
INV5 = pow(5, MOD - 2, MOD)


def geometric_sum(ratio: int, terms: int) -> int:
    if terms == 0:
        return 0
    if terms == 1:
        return 1
    if terms % 2 == 0:
        half = geometric_sum(ratio, terms // 2)
        return half * (1 + pow(ratio, terms // 2, MOD)) % MOD
    return (1 + ratio * geometric_sum(ratio, terms - 1)) % MOD


def solve() -> None:
    data = sys.stdin.read().split()
    if len(data) < 2:
        return
    x_text = data[0]
    repeat_count = int(data[1])
    digits = [ord(ch) - 48 for ch in x_text]
    digit_count = len(digits)
    total_length = digit_count * repeat_count

    x_value = 0
    for digit in digits:
        x_value = (x_value * 10 + digit) % MOD
    s_value = x_value * geometric_sum(pow(10, digit_count, MOD), repeat_count) % MOD

    first_big = -1
    for index, digit in enumerate(digits):
        if digit >= 5:
            first_big = index
            break

    if first_big == -1:
        weighted_sum = 0
        power5 = 5
        for digit in reversed(digits):
            weighted_sum = (weighted_sum + digit * power5) % MOD
            power5 = power5 * 5 % MOD
        exp_sum = weighted_sum * geometric_sum(pow(5, digit_count, MOD), repeat_count) % MOD
        coeff_sum = (repeat_count % MOD) * (sum(digits) % MOD) % MOD
        responsible = (INV4 * (exp_sum - coeff_sum) + 1) % MOD
    else:
        pow5_total = pow(5, total_length, MOD)
        inv5_power = 1
        exp_sum = 0
        coeff_sum = 0
        for index in range(first_big + 1):
            coeff = digits[index] if index < first_big else 5
            exp_sum = (exp_sum + coeff * pow5_total % MOD * inv5_power) % MOD
            coeff_sum += coeff
            inv5_power = inv5_power * INV5 % MOD
        responsible = INV4 * (exp_sum - coeff_sum) % MOD
        suffix_all_nine = all(digit == 9 for digit in digits[first_big:])
        s_matches = digits[first_big] == 9 and suffix_all_nine and (repeat_count == 1 or first_big == 0)
        if s_matches:
            responsible = (responsible + 1) % MOD

    answer = (s_value - responsible + 1) % MOD
    sys.stdout.write(str(answer))


if __name__ == "__main__":
    solve()
