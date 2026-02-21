import math

p_percent, n = map(int, input().split())

p = p_percent / 100
q = 1 - p

# P(X <= 2)
p0 = q**n
p1 = n * p * (q**(n-1))
p2 = math.comb(n, 2) * (p**2) * (q**(n-2))

ans1 = p0 + p1 + p2

# P(X >= 2)
ans2 = 1 - (p0 + p1)

print(f"{ans1:.3f}")
print(f"{ans2:.3f}")
