#!/bin/python3

import os

MOD = 7_340_033


# Complete the 'parityParty' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER n
#  2. INTEGER a
#  3. INTEGER b
#  4. INTEGER c
#
def parityParty(n, a, b, c):
    # Answer = n! [x^n] sinh(x)^a cosh(x)^b e^(c x)
    #        = 2^-(a+b) * sum_s g_s (c - a - b + 2s)^n,
    # where g_s are the coefficients of (t - 1)^a (t + 1)^b.
    total_ab = a + b
    diff_ab = a - b

    # Coefficients via (t^2 - 1) g' = ((a + b) t + (a - b)) g, giving
    # (s + 1) g_{s+1} = (s - 1 - a - b) g_{s-1} - (a - b) g_s.
    coeffs = [0] * (total_ab + 1)
    coeffs[0] = MOD - 1 if a % 2 else 1  # (-1)^a
    for s in range(total_ab):
        prev = coeffs[s - 1] if s >= 1 else 0
        value = (s - 1 - total_ab) * prev - diff_ab * coeffs[s]
        coeffs[s + 1] = value % MOD * pow(s + 1, MOD - 2, MOD) % MOD

    result = 0
    base = c - total_ab
    for s in range(total_ab + 1):
        if coeffs[s]:
            result = (result + coeffs[s] * pow((base + 2 * s) % MOD, n, MOD)) % MOD
    result = result * pow(pow(2, total_ab, MOD), MOD - 2, MOD) % MOD
    return result


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    n = int(first_multiple_input[0])

    a = int(first_multiple_input[1])

    b = int(first_multiple_input[2])

    c = int(first_multiple_input[3])

    result = parityParty(n, a, b, c)

    fptr.write(str(result) + '\n')

    fptr.close()
