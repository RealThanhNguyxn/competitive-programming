#!/bin/python3

import math
import os
import random
import re
import sys


def chain_lengths(positions):
    # Maximal runs of consecutive occupied positions on the circle.
    ordered = sorted(positions)
    lengths = []
    run = 1
    for i in range(1, len(ordered)):
        if ordered[i] == ordered[i - 1] + 1:
            run += 1
        else:
            lengths.append(run)
            run = 1
    lengths.append(run)
    if len(lengths) > 1 and ordered[0] == 0 and ordered[-1] == 999:
        lengths[0] += lengths[-1]
        lengths.pop()
    return lengths


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts INTEGER_ARRAY V as parameter.
#

def solve(V):
    n = len(V)
    if n <= 1:
        return 0
    # Ants that bounce off each other meet exactly as often as
    # ghost ants passing through each other. An opposite-direction
    # pair meets every 5000 seconds: 200000 times up to time
    # 1000000006, plus one extra meeting when the clockwise ant
    # starts exactly 1 metre behind the counter-clockwise ant.
    # The number of opposite-direction pairs is maximized by
    # splitting directions as evenly as possible; the extra
    # meetings come from "+-" adjacencies inside chains of
    # consecutive positions.
    lengths = chain_lengths(V)
    plus_capacity = sum(length // 2 for length in lengths)
    zero_gain_slots = sum(1 for length in lengths if length % 2 == 1)

    def bonus(plus_count):
        if plus_count <= plus_capacity:
            return plus_count
        extra = plus_count - plus_capacity
        if extra <= zero_gain_slots:
            return plus_capacity
        return plus_capacity - (extra - zero_gain_slots)

    half = n // 2
    best_bonus = max(bonus(half), bonus(n - half))
    meetings = 200000 * half * (n - half) + best_bonus
    return 2 * meetings


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    V_count = int(input().strip())

    V = list(map(int, input().rstrip().split()))

    result = solve(V)

    fptr.write(str(result) + '\n')

    fptr.close()
