n, x = map(int, input().split())
subjects = []
for _ in range(x):
    subjects.append(list(map(float, input().split())))
for scores in zip(*subjects):
    print(sum(scores) / x)
