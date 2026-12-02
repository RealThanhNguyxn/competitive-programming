import sys


def distinct_residues(c, m, n):
    if n < 2 or m == 1:
        return 0
    # a_i = C * F_i (mod M) with F the Fibonacci numbers, and
    # F_{2i} F_{2j} + F_{2i+1} F_{2j+1} = F_{2(i+j)+1}, so each
    # scalar product depends only on s = i + j, which ranges over
    # 3..2n-1 with i != j. The Fibonacci indices needed are the
    # odd numbers 2s+1 from 7 to 4n-1.
    c_squared = (c % m) * (c % m) % m
    residues = set()
    fib_k, fib_next = 0, 1 % m  # F_0, F_1
    max_index = 4 * n - 1
    for k in range(max_index + 1):
        if k >= 7 and k % 2 == 1:
            residues.add(c_squared * fib_k % m)
        fib_k, fib_next = fib_next, (fib_k + fib_next) % m
    return len(residues) % m


def main():
    data = list(map(int, sys.stdin.read().split()))
    if len(data) < 3:
        return
    c, m, n = data[0], data[1], data[2]
    print(distinct_residues(c, m, n))


if __name__ == '__main__':
    main()
