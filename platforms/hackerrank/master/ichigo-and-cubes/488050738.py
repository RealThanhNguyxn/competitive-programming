import sys

MOD = 10 ** 9 + 7


def cut_cubes(p, q, r):
    # The plane x/p + y/q + z/r = 1 cuts the unit cube with lower
    # corner (i, j, k) exactly when i/p + j/q + k/r < 1 and
    # (i+1)/p + (j+1)/q + (k+1)/r > 1. Counting lattice points
    # below the plane and below its shift by (1, 1, 1), the two
    # counts differ only on the three coordinate faces; each face
    # contributes ((p+1)(q+1) - 2) / 2 by symmetry (p, q, r are
    # pairwise coprime, so the plane meets lattice points only at
    # A, B, C). The total simplifies to (pq + pr + qr - 1) / 2.
    return ((p * q + p * r + q * r - 1) // 2) % MOD


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    out = []
    index = 1
    for _ in range(t):
        p, q, r = data[index], data[index + 1], data[index + 2]
        index += 3
        out.append(str(cut_cubes(p, q, r)))
    sys.stdout.write('\n'.join(out))


if __name__ == '__main__':
    main()
