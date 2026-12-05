import sys

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return

    n, m = data[0], data[1]
    if m < n or m > 2 * n:
        print(-1)
        return

    SHIFT = 22
    MASK = (1 << SHIFT) - 1

    s = [(data[2 + 2 * i] << SHIFT) | data[3 + 2 * i] for i in range(n)]
    offset = 2 + 2 * n
    t = {(data[offset + 2 * i] << SHIFT) | data[offset + 1 + 2 * i] for i in range(m)}

    s_min, s_max = min(s), max(s)
    t_min, t_max = min(t), max(t)

    d1 = t_min - s_min
    d2 = t_max - s_max

    covered = {x + d1 for x in s}
    if d1 != d2:
        covered.update(x + d2 for x in s)

    if covered != t:
        print(-1)
        return

    k1_r = (t_min >> SHIFT) - (s_min >> SHIFT)
    k1_c = (t_min & MASK) - (s_min & MASK)

    if d1 == d2:
        print(1)
        print(k1_r, k1_c)
    else:
        k2_r = (t_max >> SHIFT) - (s_max >> SHIFT)
        k2_c = (t_max & MASK) - (s_max & MASK)
        print(2)
        print(k1_r, k1_c)
        print(k2_r, k2_c)

if __name__ == "__main__":
    solve()
