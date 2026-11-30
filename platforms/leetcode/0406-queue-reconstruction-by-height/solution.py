class Solution:
    def reconstructQueue(self, people: list[list[int]]) -> list[list[int]]:
        people.sort(key=lambda person: (person[0], -person[1]))
        n = len(people)

        tree = [0] * (n + 1)
        for i in range(1, n + 1):
            tree[i] += 1
            nxt = i + (i & -i)
            if nxt <= n:
                tree[nxt] += tree[i]

        def add(i, delta):
            while i <= n:
                tree[i] += delta
                i += i & -i

        def find_kth(k):
            idx = 0
            bit = 1 << n.bit_length()
            while bit:
                nxt = idx + bit
                if nxt <= n and tree[nxt] < k:
                    k -= tree[nxt]
                    idx = nxt
                bit >>= 1
            return idx + 1

        queue = [None] * n
        for height, k in people:
            pos = find_kth(k + 1)
            queue[pos - 1] = [height, k]
            add(pos, -1)

        return queue
