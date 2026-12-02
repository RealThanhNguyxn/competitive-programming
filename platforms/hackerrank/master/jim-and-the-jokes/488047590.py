#!/bin/python3

import math
import os
import random
import re
import sys
from collections import Counter


#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts 2D_INTEGER_ARRAY dates as parameter.
#

def event_value(month, day):
    # The day's decimal digits read in base `month`; invalid
    # when the base is 1 or some digit is not below the base.
    if month < 2:
        return None
    tens, ones = divmod(day, 10)
    if tens >= month or ones >= month:
        return None
    return tens * month + ones


def solve(dates):
    value_counts = Counter()
    for month, day in dates:
        value = event_value(month, day)
        if value is not None:
            value_counts[value] += 1
    # Each pair of events sharing a value forms one joke.
    return sum(count * (count - 1) // 2
               for count in value_counts.values())


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    n = int(input().strip())

    dates = []

    for _ in range(n):
        dates.append(list(map(int, input().rstrip().split())))

    result = solve(dates)

    fptr.write(str(result) + '\n')

    fptr.close()
