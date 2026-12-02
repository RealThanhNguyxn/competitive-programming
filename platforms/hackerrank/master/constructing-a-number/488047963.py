#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'canConstruct' function below.
#
# The function is expected to return a STRING.
# The function accepts INTEGER_ARRAY a as parameter.
#

def canConstruct(a):
    # A number is divisible by 3 exactly when the sum of its
    # digits is, and reordering digits never changes that sum.
    digit_sum = sum(int(digit) for number in a for digit in str(number))
    return 'Yes' if digit_sum % 3 == 0 else 'No'


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        n = int(input().strip())

        a = list(map(int, input().rstrip().split()))

        result = canConstruct(a)

        fptr.write(result + '\n')

    fptr.close()
