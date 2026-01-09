#!/bin/python3

import sys

def diagonalDifference(arr):
    n = len(arr)
    primary = 0
    secondary = 0
    for i in range(n):
        primary += arr[i][i]
        secondary += arr[i][n - 1 - i]
    return abs(primary - secondary)

if __name__ == "__main__":
    data = sys.stdin.read().strip().split()
    n = int(data[0])
    arr = []
    idx = 1
    for _ in range(n):
        row = list(map(int, data[idx:idx+n]))
        idx += n
        arr.append(row)

    print(diagonalDifference(arr))
