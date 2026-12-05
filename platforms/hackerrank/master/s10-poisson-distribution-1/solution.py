import math

# Read inputs
mean = float(input())
k = int(input())

# Calculate Poisson probability
poisson_prob = (math.pow(mean, k) * math.exp(-mean)) / math.factorial(k)

# Print rounded to 3 decimal places
print(f"{poisson_prob:.3f}")
