# Initialize lists to store X and Y values
X = []
Y = []

# Read inputs
for _ in range(5):
    x, y = map(int, input().split())
    X.append(x)
    Y.append(y)

n = len(X)

# Calculate the required sums
sum_x = sum(X)
sum_y = sum(Y)
sum_xy = sum([X[i] * Y[i] for i in range(n)])
sum_x_squared = sum([x**2 for x in X])

# Calculate slope (b)
b = (n * sum_xy - sum_x * sum_y) / (n * sum_x_squared - sum_x**2)

# Calculate y-intercept (a)
mean_x = sum_x / n
mean_y = sum_y / n
a = mean_y - b * mean_x

# Predict the value of y for x = 80
x_pred = 80
y_pred = a + b * x_pred

# Print rounded to 3 decimal places
print(f"{y_pred:.3f}")
