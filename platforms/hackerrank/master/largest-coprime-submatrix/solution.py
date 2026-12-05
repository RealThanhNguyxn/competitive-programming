#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts 2D_INTEGER_ARRAY matrix as parameter.
#

def solve(matrix):
    gcd = math.gcd
    rows = len(matrix)
    cols = len(matrix[0])
    if rows > cols:
        # Fewer row pairs when the smaller dimension is rows.
        matrix = [list(column) for column in zip(*matrix)]
        rows, cols = cols, rows

    whole_gcd = 0
    for row in matrix:
        for value in row:
            whole_gcd = gcd(whole_gcd, value)
    if whole_gcd > 1:
        return rows * cols

    best = 0
    for top in range(rows):
        column_gcds = [0] * cols
        active_columns = cols
        for bottom in range(top, rows):
            row = matrix[bottom]
            for j in range(cols):
                if column_gcds[j] != 1:
                    column_gcds[j] = gcd(column_gcds[j], row[j])
                    if column_gcds[j] == 1:
                        active_columns -= 1
            if active_columns == 0:
                break
            height = bottom - top + 1
            if height * cols <= best:
                continue
            # Widest column segment whose gcd exceeds 1, found
            # by tracking distinct subarray gcds ending at each
            # column; the submatrix gcd over a segment is the
            # gcd of the column gcds in it.
            segments = []
            for right in range(cols):
                value = column_gcds[right]
                new_segments = [(value, right)]
                for segment_gcd, left in segments:
                    merged = gcd(segment_gcd, value)
                    if merged == new_segments[-1][0]:
                        new_segments[-1] = (merged, left)
                    else:
                        new_segments.append((merged, left))
                segments = new_segments
                for segment_gcd, left in segments:
                    if segment_gcd > 1:
                        area = height * (right - left + 1)
                        if area > best:
                            best = area
            if best == rows * cols:
                return best
    return best


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    n = int(first_multiple_input[0])

    m = int(first_multiple_input[1])

    matrix = []

    for _ in range(n):
        matrix.append(list(map(int, input().rstrip().split())))

    result = solve(matrix)

    fptr.write(str(result) + '\n')

    fptr.close()
