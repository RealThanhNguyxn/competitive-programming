#!/bin/python3

import math
import os
import random
import re
import sys

MOD = 10 ** 9


def initial_terms(a, b, c, d, e, f, g, h, last_index):
    # Directly compute x[0..last_index] and y[0..last_index];
    # terms with a negative index equal 1 by definition.
    xs = []
    ys = []
    d_power = 1
    h_power = 1
    for i in range(last_index + 1):
        x_lag = xs[i - a] if i - a >= 0 else 1
        y_lag_b = ys[i - b] if i - b >= 0 else 1
        y_lag_c = ys[i - c] if i - c >= 0 else 1
        xs.append((x_lag + y_lag_b + y_lag_c + i * d_power) % MOD)

        y_lag = ys[i - e] if i - e >= 0 else 1
        x_lag_f = xs[i - f] if i - f >= 0 else 1
        x_lag_g = xs[i - g] if i - g >= 0 else 1
        ys.append((y_lag + x_lag_f + x_lag_g + i * h_power) % MOD)

        d_power = d_power * d % MOD
        h_power = h_power * h % MOD
    return xs, ys


def characteristic_polynomial(a, b, c, d, e, f, g, h):
    # Both sequences are annihilated by
    #   chi(S) * (S - d)^2 * (S - h)^2,
    # where S is the forward shift and chi is the characteristic
    # polynomial of the homogeneous part, built from
    #   D(z) = (1 - z^a)(1 - z^e) - (z^b + z^c)(z^f + z^g).
    d_coeffs = {}
    for power, coeff in ((0, 1), (a, -1), (e, -1), (a + e, 1),
                         (b + f, -1), (b + g, -1),
                         (c + f, -1), (c + g, -1)):
        d_coeffs[power] = d_coeffs.get(power, 0) + coeff

    state_size = max(a, f, g) + max(e, b, c)
    chi = [0] * (state_size + 1)
    for power, coeff in d_coeffs.items():
        chi[state_size - power] += coeff

    poly = chi
    for root in (d, d, h, h):
        # Multiply by (S - root).
        new_poly = [0] * (len(poly) + 1)
        for i, coeff in enumerate(poly):
            new_poly[i] = (new_poly[i] - coeff * root) % MOD
            new_poly[i + 1] = (new_poly[i + 1] + coeff) % MOD
        poly = new_poly
    return poly


def multiply_mod(p, q, poly, order):
    # Multiply two polynomials of degree < order, reducing
    # powers >= order with S^order = -sum(poly[j] * S^j).
    result = [0] * (2 * order - 1)
    for i, p_coeff in enumerate(p):
        if p_coeff:
            for j, q_coeff in enumerate(q):
                if q_coeff:
                    result[i + j] = (result[i + j]
                                     + p_coeff * q_coeff) % MOD
    for i in range(2 * order - 2, order - 1, -1):
        coeff = result[i] % MOD
        if coeff:
            base = i - order
            for j in range(order):
                result[base + j] = (result[base + j]
                                    - coeff * poly[j]) % MOD
    return result[:order]


def nth_term_coefficients(n, poly, order):
    # Coefficients c with S^n = sum(c[i] * S^i) modulo poly,
    # so the nth term equals sum(c[i] * term[i]).
    result = [1] + [0] * (order - 1)
    base = [0, 1] + [0] * (order - 2)
    while n > 0:
        if n & 1:
            result = multiply_mod(result, base, poly, order)
        base = multiply_mod(base, base, poly, order)
        n >>= 1
    return result


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER_ARRAY.
# The function accepts following parameters:
#  1. INTEGER a
#  2. INTEGER b
#  3. INTEGER c
#  4. INTEGER d
#  5. INTEGER e
#  6. INTEGER f
#  7. INTEGER g
#  8. INTEGER h
#  9. LONG_INTEGER n
#

def solve(a, b, c, d, e, f, g, h, n):
    if n <= 4000:
        xs, ys = initial_terms(a, b, c, d, e, f, g, h, n)
        return [xs[n], ys[n]]

    poly = characteristic_polynomial(a, b, c, d, e, f, g, h)
    order = len(poly) - 1
    xs, ys = initial_terms(a, b, c, d, e, f, g, h, order - 1)
    coeffs = nth_term_coefficients(n, poly, order)
    x_n = sum(coeff * term for coeff, term in zip(coeffs, xs)) % MOD
    y_n = sum(coeff * term for coeff, term in zip(coeffs, ys)) % MOD
    return [x_n, y_n]


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        first_multiple_input = input().rstrip().split()

        a = int(first_multiple_input[0])

        b = int(first_multiple_input[1])

        c = int(first_multiple_input[2])

        d = int(first_multiple_input[3])

        e = int(first_multiple_input[4])

        f = int(first_multiple_input[5])

        g = int(first_multiple_input[6])

        h = int(first_multiple_input[7])

        n = int(first_multiple_input[8])

        result = solve(a, b, c, d, e, f, g, h, n)

        fptr.write(' '.join(map(str, result)))
        fptr.write('\n')

    fptr.close()
