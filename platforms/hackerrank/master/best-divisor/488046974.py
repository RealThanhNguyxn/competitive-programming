#!/bin/python3

import math
import os
import random
import re
import sys


def digit_sum(value):
    total = 0
    while value > 0:
        total += value % 10
        value //= 10
    return total


if __name__ == '__main__':
    n = int(input().strip())

    best = 1
    best_sum = digit_sum(1)
    divisor = 1
    while divisor * divisor <= n:
        if n % divisor == 0:
            for candidate in (divisor, n // divisor):
                candidate_sum = digit_sum(candidate)
                if candidate_sum > best_sum or (
                        candidate_sum == best_sum and candidate < best):
                    best = candidate
                    best_sum = candidate_sum
        divisor += 1

    print(best)
