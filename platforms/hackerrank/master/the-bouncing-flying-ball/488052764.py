import sys
from math import gcd


def solve_case(L, W, H, a, b, c, d, e, f, p, q, r, N):
    sizes = (L, W, H)
    starts = (p, q, r)
    targets = ((a, b, c), (d, e, f))

    # options[axis][v + N][target]: list of (alpha, beta) meaning
    # the axis matches at integer times t == alpha (mod beta), or
    # None if this axis can never match. Hit times of a primitive
    # direction are integers, since t = x/y in lowest terms would
    # force y to divide every component.
    options = []
    beta0 = []
    for axis in range(3):
        modulus = 2 * sizes[axis]
        start = starts[axis]
        axis_options = []
        axis_beta0 = []
        for v in range(-N, N + 1):
            if v == 0:
                axis_beta0.append(1)
            else:
                axis_beta0.append(modulus // gcd(abs(v), modulus))
            per_target = []
            for target in range(2):
                u = targets[target][axis]
                if v == 0:
                    if (u - start) % modulus == 0 or \
                       (-u - start) % modulus == 0:
                        per_target.append([(0, 1)])
                    else:
                        per_target.append(None)
                else:
                    g = gcd(abs(v), modulus)
                    beta = modulus // g
                    inv = pow((v // g) % beta, -1, beta) if beta > 1 else 0
                    opts = []
                    for eps in {(u - start) % modulus,
                                (-u - start) % modulus}:
                        if eps % g == 0:
                            alpha = (eps // g * inv) % beta if beta > 1 else 0
                            opts.append((alpha, beta))
                    per_target.append(opts if opts else None)
            axis_options.append(per_target)
        options.append(axis_options)
        beta0.append(axis_beta0)

    merge_cache = {}

    def merge(a1, b1, a2, b2):
        # Combine t == a1 (mod b1) with t == a2 (mod b2).
        key = (b1, b2)
        cached = merge_cache.get(key)
        if cached is None:
            g = gcd(b1, b2)
            b2g = b2 // g
            inv = pow((b1 // g) % b2g, -1, b2g) if b2g > 1 else 0
            cached = (g, inv, b1 // g * b2)
            merge_cache[key] = cached
        g, inv, lcm = cached
        diff = a2 - a1
        if diff % g:
            return None
        k = (diff // g * inv) % (b2 // g)
        return ((a1 + b1 * k) % lcm, lcm)

    pair_cache = {}

    def pair_options(dx, dy, target):
        # Merged (alpha, beta) options for the first two axes.
        key = (dx, dy, target)
        if key in pair_cache:
            return pair_cache[key]
        opts0 = options[0][dx + N][target]
        opts1 = options[1][dy + N][target]
        if opts0 is None or opts1 is None:
            pair_cache[key] = None
            return None
        merged = []
        for a1, b1 in opts0:
            for a2, b2 in opts1:
                res = merge(a1, b1, a2, b2)
                if res is not None:
                    merged.append(res)
        result = merged if merged else None
        pair_cache[key] = result
        return result

    def first_last(dx, dy, dz, target, period):
        # (first hit time > 0, last hit time in (0, period)) or None.
        pairs = pair_options(dx, dy, target)
        if pairs is None:
            return None
        opts2 = options[2][dz + N][target]
        if opts2 is None:
            return None
        first = None
        last = 0
        reachable = False
        for a12, b12 in pairs:
            for a3, b3 in opts2:
                res = merge(a12, b12, a3, b3)
                if res is None:
                    continue
                reachable = True
                t = res[0]
                if t > 0:
                    if first is None or t < first:
                        first = t
                    if t > last:
                        last = t
        if not reachable:
            return None
        if first is None:
            first = period
        return (first, last)

    count = [0, 0]
    for dx in range(0, N + 1):
        for dy in range(-N, N + 1):
            if dx == 0 and dy < 0:
                continue
            for dz in range(-N, N + 1):
                if dx == 0 and dy == 0 and dz <= 0:
                    continue
                if gcd(gcd(dx, abs(dy)), abs(dz)) != 1:
                    continue
                # Scaled copies k*(dx,dy,dz) share the same winner;
                # the reversed direction is handled via last hits.
                mult = N // max(dx, abs(dy), abs(dz))
                period = beta0[0][dx + N]
                period = period // gcd(period, beta0[1][dy + N]) \
                    * beta0[1][dy + N]
                period = period // gcd(period, beta0[2][dz + N]) \
                    * beta0[2][dz + N]
                res0 = first_last(dx, dy, dz, 0, period)
                res1 = first_last(dx, dy, dz, 1, period)
                f0 = res0[0] if res0 else None
                f1 = res1[0] if res1 else None
                if f0 is not None and (f1 is None or f0 <= f1):
                    count[0] += mult
                if f1 is not None and (f0 is None or f1 <= f0):
                    count[1] += mult
                l0 = res0[1] if res0 else None
                l1 = res1[1] if res1 else None
                if l0 is not None and (l1 is None or l0 >= l1):
                    count[0] += mult
                if l1 is not None and (l0 is None or l1 >= l0):
                    count[1] += mult
    return count[0], count[1]


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    t = data[0]
    pos = 1
    out = []
    for _ in range(t):
        case = data[pos:pos + 13]
        pos += 13
        s, c = solve_case(*case)
        out.append(f"{s} {c}")
    sys.stdout.write("\n".join(out))


if __name__ == '__main__':
    main()
