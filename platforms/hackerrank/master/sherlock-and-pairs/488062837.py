import sys
from collections import Counter


def solve(a):
    frequencies = Counter(a)
    return sum(count * (count - 1) for count in frequencies.values())


def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    test_cases = data[0]
    position = 1
    answers = []
    for _ in range(test_cases):
        n = data[position]
        position += 1
        a = data[position:position + n]
        position += n
        answers.append(str(solve(a)))
    sys.stdout.write("\n".join(answers))


if __name__ == "__main__":
    main()
