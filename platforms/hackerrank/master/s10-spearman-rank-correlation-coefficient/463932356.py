n = int(input())
x = list(map(float, input().split()))
y = list(map(float, input().split()))

def get_ranks(arr):
    sorted_arr = sorted(arr)
    rank = {v: i + 1 for i, v in enumerate(sorted_arr)}
    return [rank[v] for v in arr]

rx = get_ranks(x)
ry = get_ranks(y)

sum_d2 = 0
for a, b in zip(rx, ry):
    d = a - b
    sum_d2 += d * d

rho = 1 - (6 * sum_d2) / (n * (n * n - 1))
print(f"{rho:.3f}")
