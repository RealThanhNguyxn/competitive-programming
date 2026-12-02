import sys


def solve(n, m, p):
    # Track the element ending at position m backwards through the
    # sliding windows. With s the window start and d = x - s the
    # offset of the tracked position x inside the window, one
    # backward step sends d to p[d + 1] (1-based p). The orbit
    # d_1 = p_1, d_{t+1} = p[d_t + 1] always reaches n within n
    # steps; reaching n at step t means the answer is m - t + n.
    d = p[0]
    t = 1
    while t < m and d != n:
        d = p[d]
        t += 1
    if d == n:
        return m - t + n
    return d


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    p = data[2:2 + n]
    print(solve(n, m, p))


if __name__ == '__main__':
    main()
