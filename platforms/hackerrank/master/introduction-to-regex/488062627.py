import re
for _ in range(int(input())):
    s = input().strip()
    print(bool(re.match(r'^[+-]?[0-9]*\.[0-9]+$', s)))
