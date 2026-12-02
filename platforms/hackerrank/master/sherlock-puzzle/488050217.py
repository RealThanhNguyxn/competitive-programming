import sys
from bisect import bisect_left


def longest_valid_length(k, s):
    n = len(s)
    # Value +3 for '1' and -2 for '0': a substring is valid exactly
    # when its total value is >= 0.
    prefix = [0] * (n + 1)
    for i, ch in enumerate(s):
        prefix[i + 1] = prefix[i] + (3 if ch == '1' else -2)
    total = prefix[n]
    if total >= 0:
        # The whole repeated string already satisfies the condition.
        return n * k
    drop = -total
    prefix_min = min(prefix)
    # Record lows of the prefix sums: record_a[r] is the first index
    # whose prefix value is a new minimum. For any threshold x, the
    # smallest index a with prefix[a] <= x is one of these records.
    record_a = []
    record_neg_value = []
    current_min = None
    for a, value in enumerate(prefix):
        if current_min is None or value < current_min:
            record_a.append(a)
            record_neg_value.append(-value)
            current_min = value

    def first_index_at_most(x):
        return record_a[bisect_left(record_neg_value, -x)]

    # For an end position with offset b in some copy, the best start
    # is the earliest index whose repeated-prefix value does not
    # exceed the end value. That start sits D copies earlier, where
    # D = floor((prefix[b] - prefix_min) / drop), capped at k - 1.
    answer = 0
    max_copies_back = k - 1
    for b in range(n + 1):
        end_value = prefix[b]
        copies_back = (end_value - prefix_min) // drop
        if copies_back <= max_copies_back:
            length = (copies_back * n + b
                      - first_index_at_most(end_value - copies_back * drop))
        else:
            length = (max_copies_back * n + b
                      - first_index_at_most(end_value
                                            - max_copies_back * drop))
        if length > answer:
            answer = length
    return answer


def main():
    data = sys.stdin.read().split()
    if not data:
        return
    k = int(data[0])
    s = data[1] if len(data) > 1 else ''
    print(longest_valid_length(k, s))


if __name__ == '__main__':
    main()
