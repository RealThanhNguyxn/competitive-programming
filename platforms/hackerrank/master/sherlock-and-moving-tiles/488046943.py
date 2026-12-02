#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'movingTiles' function below.
#
# The function is expected to return a DOUBLE_ARRAY.
# The function accepts following parameters:
#  1. INTEGER l
#  2. INTEGER s1
#  3. INTEGER s2
#  4. INTEGER_ARRAY queries
#

def movingTiles(l, s1, s2, queries):
    # The overlap is a square whose side shrinks linearly:
    # side(t) = l - |s1 - s2| * t / sqrt(2). Setting side^2 = q
    # gives t = (l - sqrt(q)) * sqrt(2) / |s1 - s2|.
    speed = abs(s1 - s2)
    answers = []
    for q in queries:
        side = math.sqrt(q)
        if side >= l:
            answers.append(0.0)
        else:
            answers.append((l - side) * math.sqrt(2) / speed)
    return answers


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    first_multiple_input = input().rstrip().split()

    l = int(first_multiple_input[0])

    s1 = int(first_multiple_input[1])

    s2 = int(first_multiple_input[2])

    queries_count = int(input().strip())

    queries = []

    for _ in range(queries_count):
        queries_item = int(input().strip())
        queries.append(queries_item)

    result = movingTiles(l, s1, s2, queries)

    fptr.write('\n'.join(map(str, result)))
    fptr.write('\n')

    fptr.close()
