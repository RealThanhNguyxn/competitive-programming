from collections import Counter
X = int(input())
sizes = list(map(int, input().split()))
counts = Counter(sizes)
N = int(input())
money = 0
for _ in range(N):
    size, price = map(int, input().split())
    if counts[size] > 0:
        counts[size] -= 1
        money += price
print(money)
