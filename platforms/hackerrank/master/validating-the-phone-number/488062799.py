import re
for _ in range(int(input())):
    s = input().strip()
    print("YES" if re.match(r'^[789]\d{9}$', s) else "NO")
