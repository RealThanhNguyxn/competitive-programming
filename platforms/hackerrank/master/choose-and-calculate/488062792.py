import sys

MOD = 1000000007


def solve(balls, k):
    balls = sorted(balls)
    n = len(balls)
    factorial = [1] * (n + 1)
    for i in range(1, n + 1):
        factorial[i] = factorial[i - 1] * i % MOD
    inv_factorial = [1] * (n + 1)
    inv_factorial[n] = pow(factorial[n], MOD - 2, MOD)
    for i in range(n, 0, -1):
        inv_factorial[i - 1] = inv_factorial[i] * i % MOD

    def choose(total, chosen):
        if chosen < 0 or chosen > total:
            return 0
        return factorial[total] * inv_factorial[chosen] % MOD * inv_factorial[total - chosen] % MOD

    answer = 0
    for i, value in enumerate(balls):
        coefficient = choose(i, k - 1) - choose(n - 1 - i, k - 1)
        answer = (answer + (value % MOD) * coefficient) % MOD
    return answer


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n, k = data[0], data[1]
    balls = data[2:2 + n]
    print(solve(balls, k))


if __name__ == "__main__":
    main()
