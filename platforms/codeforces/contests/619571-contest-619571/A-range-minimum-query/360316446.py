import sys

def main():
    data = sys.stdin.read().split()
    t = int(data[0])
    index = 1
    out_lines = []
    
    for _ in range(t):
        n = int(data[index])
        index += 1
        arr = list(map(int, data[index:index + n]))
        index += n
        q = int(data[index])
        index += 1
        
        max_j = n.bit_length()
        st = [[0] * max_j for _ in range(n)]
        
        for i in range(n):
            st[i][0] = arr[i]
            
        for j in range(1, max_j):
            step = 1 << j
            for i in range(0, n - step + 1):
                st[i][j] = min(st[i][j - 1], st[i + (1 << (j - 1))][j - 1])
                
        for _ in range(q):
            i = int(data[index])
            j = int(data[index + 1])
            index += 2
            length = j - i + 1
            k = length.bit_length() - 1
            res = min(st[i][k], st[j - (1 << k) + 1][k])
            out_lines.append(str(res))
            
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()