import sys

MOD = 1000000007


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    count = data[0]
    numbers = data[1:]

    # For each prime, the exponents in m and n must be {b, a} in some
    # order. Summing m over all ordered pairs factors over the primes;
    # by symmetry that equals the required sum over m <= n, except
    # when every b equals a and the only pair is (A, A).
    result = 1
    has_flexible_prime = False
    for i in range(count):
        prime = numbers[3 * i]
        low_exp = numbers[3 * i + 1]
        high_exp = numbers[3 * i + 2]
        low_power = pow(prime, low_exp, MOD)
        if low_exp < high_exp:
            has_flexible_prime = True
            factor = (low_power + pow(prime, high_exp, MOD)) % MOD
        else:
            factor = low_power
        result = result * factor % MOD
    if not has_flexible_prime:
        result = result * 2 % MOD
    print(result)


if __name__ == "__main__":
    main()
