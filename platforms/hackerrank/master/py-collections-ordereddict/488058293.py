from collections import OrderedDict

d = OrderedDict()
n = int(input())
for _ in range(n):
    parts = input().rsplit(' ', 1)
    name = parts[0]
    price = int(parts[1])
    d[name] = d.get(name, 0) + price
for name, total in d.items():
    print(name, total)
