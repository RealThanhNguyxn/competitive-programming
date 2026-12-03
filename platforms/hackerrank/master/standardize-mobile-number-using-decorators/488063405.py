def wrapper(f):
    def fun(l):
        standardized = []
        for number in l:
            digits = number[-10:]
            standardized.append("+91 " + digits[:5] + " " + digits[5:])
        f(standardized)
    return fun

