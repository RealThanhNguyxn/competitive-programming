import math

# Read inputs
tickets_left = float(input())
students = float(input())
mean = float(input())
std = float(input())

# Central Limit Theorem properties for the sum
sum_mean = students * mean
sum_std = math.sqrt(students) * std

# Calculate Cumulative Distribution Function (CDF)
def cdf(x, mu, sigma):
    return 0.5 * (1 + math.erf((x - mu) / (sigma * math.sqrt(2))))

probability = cdf(tickets_left, sum_mean, sum_std)

# Print rounded to 4 decimal places
print(f"{probability:.4f}")
