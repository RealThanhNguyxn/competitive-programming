import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    t = data[0]
    p = 1
    out = []

    for _ in range(t):
        n = data[p]; m = data[p+1]; p += 2
        h = data[p:p+n]; p += n

        # nxt[i] = first position > i with h[pos] > h[i] (1-based). if none => n+1
        nxt = [n + 1] * (n + 2)
        st = []  # stack of indices, heights strictly decreasing

        for i in range(n, 0, -1):  # i: 1..n
            hi = h[i - 1]
            while st and h[st[-1] - 1] <= hi:
                st.pop()
            nxt[i] = st[-1] if st else n + 1
            st.append(i)

        ok = 0
        for _ in range(m):
            a = data[p]; b = data[p+1]; p += 2
            if b <= nxt[a]:
                ok += 1
        out.append(str(ok))

    sys.stdout.write("\n".join(out))

if __name__ == "__main__":
    main()
