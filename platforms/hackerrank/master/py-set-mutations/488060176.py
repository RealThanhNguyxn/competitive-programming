# Enter your code here. Read input from STDIN. Print output to STDOUT
input()
s = set(map(int, input().split()))
for _ in range(int(input())):
    op = input().split()[0]
    t = set(map(int, input().split()))
    if op == 'update':
        s.update(t)
    elif op == 'intersection_update':
        s.intersection_update(t)
    elif op == 'difference_update':
        s.difference_update(t)
    else:
        s.symmetric_difference_update(t)
print(sum(s))
