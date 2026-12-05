import sys


def count_subarrays(values, k):
    counts = [0] * k
    counts[0] = 1
    remainder = 0
    answer = 0
    for value in values:
        remainder = (remainder + value) % k
        answer += counts[remainder]
        counts[remainder] += 1
    return answer


def main():
    data = iter(sys.stdin.buffer.read().split())
    test_cases = int(next(data))
    answers = []
    for _ in range(test_cases):
        n = int(next(data))
        k = int(next(data))
        values = [int(next(data)) for _ in range(n)]
        answers.append(str(count_subarrays(values, k)))
    sys.stdout.write("\n".join(answers))


if __name__ == "__main__":
    main()
