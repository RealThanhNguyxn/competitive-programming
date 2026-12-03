# Enter your code here. Read input from STDIN. Print output to STDOUT
from collections import Counter
input()
c = Counter(input().split())
for k, v in c.items():
    if v == 1:
        print(k)
