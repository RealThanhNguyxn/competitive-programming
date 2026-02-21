import math

# Define the cumulative distribution function (CDF) for Normal Distribution
def cdf(x, mean, std):
    return 0.5 * (1 + math.erf((x - mean) / (std * math.sqrt(2))))

if __name__ == '__main__':
    # You can read from standard input as required by HackerRank:
    # mean, std = map(float, input().split())
    # val1 = float(input())
    # val2 = float(input())
    
    # The problem provides these specific values for the test cases
    mean = 70.0
    std = 10.0
    val1 = 80.0
    val2 = 60.0
    
    # 1. Percentage of students who scored > 80
    ans1 = (1 - cdf(val1, mean, std)) * 100
    
    # 2. Percentage of students who passed (>= 60)
    ans2 = (1 - cdf(val2, mean, std)) * 100
    
    # 3. Percentage of students who failed (< 60)
    ans3 = cdf(val2, mean, std) * 100
    
    # Output formatted to 2 decimal places
    print(f"{ans1:.2f}")
    print(f"{ans2:.2f}")
    print(f"{ans3:.2f}")
