#!/bin/python3

import math
import os
import random
import re
import sys


def final_position(n, k):
    # After all suffix reversals the balls settle into the order
    # n-1, 0, n-2, 1, n-3, 2, ... so small-numbered balls land
    # on odd positions and large-numbered balls on even ones.
    if k < n // 2:
        return 2 * k + 1
    return 2 * (n - 1 - k)


if __name__ == '__main__':
    t = int(input().strip())

    for _ in range(t):
        first_multiple_input = input().rstrip().split()

        n = int(first_multiple_input[0])

        k = int(first_multiple_input[1])

        print(final_position(n, k))
