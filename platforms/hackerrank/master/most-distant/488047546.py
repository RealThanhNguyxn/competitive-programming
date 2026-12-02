#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'solve' function below.
#
# The function is expected to return a DOUBLE.
# The function accepts 2D_INTEGER_ARRAY coordinates as parameter.
#

def solve(coordinates):
    # Every dot lies on an axis, so the farthest pair must use
    # extreme dots: the leftmost, rightmost, lowest and highest.
    extreme_points = []
    x_values = [x for x, y in coordinates if y == 0]
    y_values = [y for x, y in coordinates if x == 0]
    if x_values:
        extreme_points.append((min(x_values), 0))
        extreme_points.append((max(x_values), 0))
    if y_values:
        extreme_points.append((0, min(y_values)))
        extreme_points.append((0, max(y_values)))

    max_distance = 0.0
    for i in range(len(extreme_points)):
        for j in range(i + 1, len(extreme_points)):
            x1, y1 = extreme_points[i]
            x2, y2 = extreme_points[j]
            distance = math.hypot(x1 - x2, y1 - y2)
            if distance > max_distance:
                max_distance = distance
    return max_distance


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    n = int(input().strip())

    coordinates = []

    for _ in range(n):
        coordinates.append(list(map(int, input().rstrip().split())))

    result = solve(coordinates)

    fptr.write(str(result) + '\n')

    fptr.close()
