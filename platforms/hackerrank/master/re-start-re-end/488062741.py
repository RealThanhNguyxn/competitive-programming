import re
s = input()
k = input()
pattern = r'(?=' + re.escape(k) + r')'
matches = list(re.finditer(pattern, s))
if matches:
    for m in matches:
        print((m.start(), m.start() + len(k) - 1))
else:
    print((-1, -1))
