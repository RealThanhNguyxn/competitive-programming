#!/bin/python3

import math
import os
import random
import re
import sys


def can_measure(a, b, c):
    # The amounts reachable in either jug are exactly the
    # multiples of gcd(a, b) up to the larger jug's capacity.
    if c > max(a, b):
        return False
    return c % math.gcd(a, b) == 0


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for _ in range(t):
        a, b, c = map(int, input().rstrip().split())

        fptr.write('YES\n' if can_measure(a, b, c) else 'NO\n')

    fptr.close()
