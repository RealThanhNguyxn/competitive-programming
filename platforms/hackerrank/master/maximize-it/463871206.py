from itertools import product

# Read K and M
K, M = map(int, input().split())

lists = []
for _ in range(K):
    # Read each list, ignoring the first integer which just denotes the length
    elements = list(map(int, input().split()))[1:]
    lists.append(elements)

# itertools.product(*lists) generates all possible combinations picking one element from each list.
# For each combination, calculate the sum of squares modulo M.
# max() will find the largest result among all combinations.
result = max(sum(x**2 for x in combination) % M for combination in product(*lists))

print(result)
