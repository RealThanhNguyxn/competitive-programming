from itertools import permutations
S, K = input().split()
K = int(K)
for p in permutations(sorted(S), K):
    print("".join(p))
