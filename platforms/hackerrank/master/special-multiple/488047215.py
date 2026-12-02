#!/bin/python3

import math
import os
import random
import re
import sys
from collections import deque


#
# Complete the 'solve' function below.
#
# The function is expected to return a STRING.
# The function accepts INTEGER n as parameter.
#

def solve(n):
    # Breadth-first search over remainders, appending 0 before 9,
    # visits candidate numbers in increasing order, so the first
    # remainder 0 reached gives the smallest valid multiple.
    start = 9 % n
    if start == 0:
        return '9'
    parent = {start: (None, '9')}
    queue = deque([start])
    while queue:
        remainder = queue.popleft()
        for digit in (0, 9):
            next_remainder = (remainder * 10 + digit) % n
            if next_remainder in parent:
                continue
            parent[next_remainder] = (remainder, str(digit))
            if next_remainder == 0:
                digits = []
                state = 0
                while state is not None:
                    previous, digit_char = parent[state]
                    digits.append(digit_char)
                    state = previous
                return ''.join(reversed(digits))
            queue.append(next_remainder)
    return ''


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        result = solve(n)

        fptr.write(result + '\n')

    fptr.close()
