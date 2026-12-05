#!/bin/python3

import sys

def staircase(n):
    for i in range(1, n + 1):
        spaces = n - i
        hashes = i
        print(" " * spaces + "#" * hashes)

if __name__ == "__main__":
    n = int(sys.stdin.readline().strip())
    staircase(n)
