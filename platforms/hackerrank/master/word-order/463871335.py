n = int(input())
word_counts = {}

# Read each word and count its occurrences
for _ in range(n):
    word = input().strip()
    # If the word is already in the dictionary, add 1 to its count
    # If not, add it to the dictionary with a count of 1
    word_counts[word] = word_counts.get(word, 0) + 1

# The number of distinct words is the length of the dictionary
print(len(word_counts))

# Print the values (counts) separated by a space
# The * operator unpacks the values so they print on a single line
print(*word_counts.values())
