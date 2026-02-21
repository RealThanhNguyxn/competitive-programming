import math

# Define the cumulative distribution function (CDF) for Normal Distribution
def cdf(x, mean, std):
    return 0.5 * (1 + math.erf((x - mean) / (std * math.sqrt(2))))

if __name__ == '__main__':
    # You can read from standard input as required by HackerRank:
    # mean, std = map(float, input().split())
    # q1 = float(input())
    # q2_lower, q2_upper = map(float, input().split())
    
    # The problem specifies these exact values
    mean = 20.0
    std = 2.0
    q1 = 19.5
    q2_lower = 20.0
    q2_upper = 22.0
    
    # Question 1: Probability of less than 19.5 hours
    prob_less_than_19_5 = cdf(q1, mean, std)
    
    # Question 2: Probability of between 20 and 22 hours
    prob_between_20_and_22 = cdf(q2_upper, mean, std) - cdf(q2_lower, mean, std)
    
    # Output formatted to 3 decimal places
    print(f"{prob_less_than_19_5:.3f}")
    print(f"{prob_between_20_and_22:.3f}")
