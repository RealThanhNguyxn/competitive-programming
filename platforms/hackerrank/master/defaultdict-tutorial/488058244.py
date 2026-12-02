from collections import defaultdict

d = defaultdict(list)
n, m = map(int, input().split())
for i in range(n):
    word = input().strip()
    d[word].append(i + 1)
for _ in range(m):
    word = input().strip()
    if word in d:
        print(' '.join(map(str, d[word])))
    else:
        print(-1)
