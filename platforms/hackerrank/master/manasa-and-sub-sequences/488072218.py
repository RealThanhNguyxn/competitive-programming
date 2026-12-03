#!/bin/python3

import os
import sys

MOD = 1000000007

#
# Complete the 'solve' function below.
#
# The function is expected to return an INTEGER.
# The function accepts STRING s as parameter.
#

def solve(s):
    # Appending digit d turns each old subsequence x into 10x + d and
    # adds d itself, so the running total follows total = 11*total + d*2^i.
    total = 0
    power_of_two = 1
    for ch in s:
        digit = ord(ch) - ord('0')
        total = (11 * total + digit * power_of_two) % MOD
        power_of_two = power_of_two * 2 % MOD
    return total

if __name__ == '__main__':
    fptr = open(os.environ['OUTPUT_PATH'], 'w')

    s = input()

    result = solve(s)

    fptr.write(str(result) + '\n')

    fptr.close()
