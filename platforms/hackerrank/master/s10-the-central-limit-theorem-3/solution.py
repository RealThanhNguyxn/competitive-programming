import math

n = int(input())
mu = float(input())
sigma = float(input())
confidence = float(input())  # không cần dùng trực tiếp vì đề đã cho z
z = float(input())

se = sigma / math.sqrt(n)
lower = mu - z * se
upper = mu + z * se

print(f"{lower:.2f}")
print(f"{upper:.2f}")
