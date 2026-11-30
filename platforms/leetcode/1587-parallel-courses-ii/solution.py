from itertools import combinations


class Solution:
    def minNumberOfSemesters(self, n: int, relations: list[list[int]], k: int) -> int:
        if not relations:
            return (n + k - 1) // k
        prereq = [0] * n
        for prev, nxt in relations:
            prereq[nxt - 1] |= 1 << (prev - 1)
        total = 1 << n
        full = total - 1
        dp = [n + 1] * total
        dp[0] = 0
        for mask in range(total):
            current = dp[mask]
            if current > n:
                continue
            avail = 0
            for i in range(n):
                if not (mask >> i) & 1 and (prereq[i] & mask) == prereq[i]:
                    avail |= 1 << i
            if avail == 0:
                continue
            bits = [1 << i for i in range(n) if (avail >> i) & 1]
            if len(bits) <= k:
                nxt = mask | avail
                if dp[nxt] > current + 1:
                    dp[nxt] = current + 1
            else:
                for combo in combinations(bits, k):
                    nxt = mask | sum(combo)
                    if dp[nxt] > current + 1:
                        dp[nxt] = current + 1
        return dp[full]

