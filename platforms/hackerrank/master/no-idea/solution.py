# Read n and m (we don't actually need to use these variables in Python)
input()

# Read the array elements. We keep this as a list to allow duplicates.
# We don't need to convert them to integers; matching string to string is faster.
arr = input().split()

# Read sets A and B and convert them to Python sets for O(1) lookups.
A = set(input().split())
B = set(input().split())

# Calculate happiness
# True evaluates to 1 and False evaluates to 0 in Python.
# So (i in A) - (i in B) will be:
#   1 if i is in A
#  -1 if i is in B
#   0 if i is in neither
happiness = sum((i in A) - (i in B) for i in arr)

print(happiness)
