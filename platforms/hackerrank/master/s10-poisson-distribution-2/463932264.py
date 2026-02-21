lam_a, lam_b = map(float, input().split())

cost_a = 160 + 40 * (lam_a + lam_a * lam_a)
cost_b = 128 + 40 * (lam_b + lam_b * lam_b)

print(f"{cost_a:.3f}")
print(f"{cost_b:.3f}")
