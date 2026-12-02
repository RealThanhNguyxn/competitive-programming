#!/bin/python3

import math
import os
import random
import re
import sys


#
# Complete the 'halloweenParty' function below.
#
# The function is expected to return a LONG_INTEGER.
# The function accepts INTEGER k as parameter.
#

def halloweenParty(k):
    # Splitting the k cuts as evenly as possible between the
    # two directions maximises the number of 1x1 pieces.
    horizontal_cuts = k // 2
    vertical_cuts = k - horizontal_cuts
    return horizontal_cuts * vertical_cuts


if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    t = int(input().strip())

    for t_itr in range(t):
        k = int(input().strip())

        result = halloweenParty(k)

        fptr.write(str(result) + '\n')

    fptr.close()
