import math

p = 1.09 / 2.09
q = 1 - p
n = 6

prob = 0
for k in range(3, 7):
    prob += math.comb(n, k) * (p**k) * (q**(n-k))

print(f"{prob:.3f}")
