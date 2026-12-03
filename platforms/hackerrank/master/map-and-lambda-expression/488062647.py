cube = lambda x: x ** 3

def fibonacci(n):
    fibs = []
    a = 0
    b = 1
    for _ in range(n):
        fibs.append(a)
        temp = a + b
        a = b
        b = temp
    return fibs

