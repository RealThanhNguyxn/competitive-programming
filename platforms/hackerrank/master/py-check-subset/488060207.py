# Enter your code here. Read input from STDIN. Print output to STDOUT
for _ in range(int(input())):
    input()
    a = set(input().split())
    input()
    b = set(input().split())
    print(a.issubset(b))
