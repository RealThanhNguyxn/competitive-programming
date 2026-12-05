#!/bin/python3

import os
import sys
from math import isqrt

#
# Complete the 'countSolutions' function below.
#
# The function is expected to return an INTEGER.
# The function accepts following parameters:
#  1. INTEGER a
#  2. INTEGER b
#  3. INTEGER c
#  4. INTEGER d
#

def ceil_half(value):
    return -((-value) // 2)


def count_along_axis(coef, limit, other_coef, other_limit, total, root_total):
    # Fix the first variable x in [1, limit]; the equation becomes
    # (2y - other_coef)^2 = total - (2x - coef)^2, so the right side
    # must be a perfect square whose roots land y in range.
    count = 0
    low = max(1, ceil_half(coef - root_total))
    high = min(limit, (coef + root_total) // 2)
    for x in range(low, high + 1):
        offset = 2 * x - coef
        remainder = total - offset * offset
        root = isqrt(remainder)
        if root * root != remainder:
            continue
        if (other_coef + root) % 2 != 0:
            continue
        y_low = (other_coef - root) // 2
        if 1 <= y_low <= other_limit:
            count += 1
        if root:
            y_high = (other_coef + root) // 2
            if 1 <= y_high <= other_limit:
                count += 1
    return count


def countSolutions(a, b, c, d):
    total = a * a + b * b
    root_total = isqrt(total)
    # Iterate over whichever variable has the smaller range.
    if c <= d:
        return count_along_axis(a, c, b, d, total, root_total)
    return count_along_axis(b, d, a, c, total, root_total)


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    q = int(input().strip())

    for q_itr in range(q):
        first_multiple_input = input().rstrip().split()

        a = int(first_multiple_input[0])

        b = int(first_multiple_input[1])

        c = int(first_multiple_input[2])

        d = int(first_multiple_input[3])

        result = countSolutions(a, b, c, d)

        fptr.write(str(result) + '\n')

    fptr.close()
