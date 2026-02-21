import math

π = math.pi


def N(x, µ, v):
    """ Normal Distribution """
    return math.exp(- (x - µ) ** 2 / (2 * v * v)) / (v * math.sqrt(2 * π))


def Φ(x, µ, σ):
    """ Cumulative Probability """
    return 1 / 2 * (1 + math.erf((x - µ) / v / math.sqrt(2)))


µ = 20
v = 2

print("{:.3f}".format(Φ(19.5, µ, v)))

print("{:.3f}".format(Φ(22, µ, v) - Φ(20, µ, v)))
