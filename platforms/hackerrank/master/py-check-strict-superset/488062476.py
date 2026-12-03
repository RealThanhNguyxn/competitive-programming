a = set(map(int, input().split()))
n = int(input())
result = True
for _ in range(n):
    other = set(map(int, input().split()))
    if not (a > other):
        result = False
print(result)
