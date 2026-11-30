class Solution:
    def lastSubstring(self, s: str) -> str:
        n = len(s)
        sa = list(range(n))
        rank = [ord(c) for c in s]
        new_rank = [0] * n
        k = 1
        while k < n:
            sa.sort(key=lambda i: (rank[i], rank[i + k] if i + k < n else -1))
            new_rank[sa[0]] = 0
            for idx in range(1, n):
                prev, cur = sa[idx - 1], sa[idx]
                prev_key = (rank[prev], rank[prev + k] if prev + k < n else -1)
                cur_key = (rank[cur], rank[cur + k] if cur + k < n else -1)
                new_rank[cur] = new_rank[prev] + (prev_key != cur_key)
            rank = new_rank[:]
            if rank[sa[-1]] == n - 1:
                break
            k *= 2
        return s[sa[-1]:]

