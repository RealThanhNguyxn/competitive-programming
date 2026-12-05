import math

# Read inputs
n = int(input())
X = list(map(float, input().split()))
Y = list(map(float, input().split()))

# Calculate means
mu_x = sum(X) / n
mu_y = sum(Y) / n

# Calculate standard deviations
std_x = math.sqrt(sum([(x - mu_x)**2 for x in X]) / n)
std_y = math.sqrt(sum([(y - mu_y)**2 for y in Y]) / n)

# Calculate covariance
covariance = sum([(X[i] - mu_x) * (Y[i] - mu_y) for i in range(n)]) / n

# Calculate Pearson correlation coefficient
pearson = covariance / (std_x * std_y)

# Print rounded to 3 decimal places
print(f"{pearson:.3f}")
