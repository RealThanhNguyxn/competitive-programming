from fractions import Fraction

# Continued fraction coefficients of pi (enough terms for this problem)
PI_CF = [
    3, 7, 15, 1, 292, 1, 1, 1, 2, 1, 3, 1, 14, 2, 1, 1, 2, 2, 2, 2, 1,
    84, 2, 1, 1, 15, 3, 13, 1, 4, 2, 6, 6, 99, 1, 2, 2, 6, 3, 5, 1, 1,
    6, 8, 1, 7, 1, 2, 3, 7, 1, 2, 1, 1, 12, 1, 1, 1, 3, 1
]

def cf_value(coeffs, k):
    """Build value from first k continued-fraction coefficients."""
    f = Fraction(0, 1)
    for i in range(k - 1, -1, -1):
        a = coeffs[i]
        if f == 0:
            f = Fraction(a, 1)
        else:
            f = a + Fraction(1, 1) / f
    return f

# Approximation of (pi - 3), using enough CF terms
P = cf_value(PI_CF, 30) - 3

def solve(L, R):
    # Build Farey/Stern-Brocot step vectors up to denominator difference
    diff = R - L
    a, b, c, d = 0, 1, 1, 1
    steps = [(0, 1), (1, 1)]

    while True:
        den = b + d
        if den > diff:
            break
        num = a + c
        steps.append((num, den))
        if P < Fraction(num, den):
            c, d = num, den
        else:
            a, b = num, den

    best = None  # (distance, denominator, numerator_shifted)

    def walk(start_p):
        nonlocal best
        q = L
        p = start_p  # numerator for approximating (pi - 3)

        while q <= R:
            dist = abs(Fraction(p, q) - P)
            cand = (dist, q, p)  # tie -> smaller q first
            if best is None or cand < best:
                best = cand

            inc_p = inc_q = 0
            for x, y in steps:
                if q + y > R:
                    break
                if abs(Fraction(p + x, q + y) - P) < dist:
                    inc_p, inc_q = x, y
                    break

            if inc_q == 0:
                break

            p += inc_p
            q += inc_q

    # Try both floor and ceil start to cover best fraction from below/above pi
    floor_p = (P.numerator * L) // P.denominator
    walk(floor_p)
    walk(floor_p + 1)

    _, q, p = best
    # Convert back from (pi - 3) to pi
    n = p + 3 * q
    return f"{n}/{q}"

if __name__ == "__main__":
    L, R = map(int, input().split())
    print(solve(L, R))
