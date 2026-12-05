#!/bin/python3

import sys

def main():
    n = int(sys.stdin.readline().strip())
    a = list(map(int, sys.stdin.readline().split()))
    print(" ".join(map(str, a[::-1])))

if __name__ == "__main__":
    main()
