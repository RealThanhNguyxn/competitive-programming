from itertools import combinations

s, k = input().split()
k = int(k)
for r in range(1, k + 1):
    for combo in combinations(sorted(s), r):
        print(''.join(combo))
