if __name__ == '__main__':
    N = int(input())
    result = []
    for _ in range(N):
        parts = input().split()
        command = parts[0]
        if command == "insert":
            result.insert(int(parts[1]), int(parts[2]))
        elif command == "print":
            print(result)
        elif command == "remove":
            result.remove(int(parts[1]))
        elif command == "append":
            result.append(int(parts[1]))
        elif command == "sort":
            result.sort()
        elif command == "pop":
            result.pop()
        elif command == "reverse":
            result.reverse()
