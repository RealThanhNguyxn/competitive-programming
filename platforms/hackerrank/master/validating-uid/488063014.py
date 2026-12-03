import re
for _ in range(int(input())):
    s = input().strip()
    upper = sum(1 for c in s if c.isupper())
    digits = sum(1 for c in s if c.isdigit())
    valid = bool(re.match(r'^[a-zA-Z0-9]{10}$', s)) and len(set(s)) == 10 and upper >= 2 and digits >= 3
    print("Valid" if valid else "Invalid")
