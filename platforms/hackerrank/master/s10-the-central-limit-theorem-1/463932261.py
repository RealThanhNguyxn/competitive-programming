import math

# Read inputs
max_weight = float(input())
n = float(input())
mean = float(input())
std = float(input())

# Central Limit Theorem properties for the sum
sum_mean = n * mean
sum_std = math.sqrt(n) * std

# Calculate Cumulative Distribution Function (CDF)
def cdf(x, mu, sigma):
    return 0.5 * (1 + math.erf((x - mu) / (sigma * math.sqrt(2))))

probability = cdf(max_weight, sum_mean, sum_std)

# Print rounded to 4 decimal places
print(f"{probability:.4f}")
