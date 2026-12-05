from collections import defaultdict
from typing import List

class Solution:
    def countPalindromePaths(self, parent: List[int], s: str) -> int:
        n = len(parent)
        tree = [[] for _ in range(n)]

        for i in range(1, n):
            tree[parent[i]].append(i)

        freq = defaultdict(int)
        freq[0] = 1   # empty/root mask
        ans = 0

        def dfs(u: int, mask: int) -> None:
            nonlocal ans

            for v in tree[u]:
                new_mask = mask ^ (1 << (ord(s[v]) - ord('a')))

                # Case 1: all counts even
                ans += freq[new_mask]

                # Case 2: exactly one odd count
                for b in range(26):
                    ans += freq[new_mask ^ (1 << b)]

                freq[new_mask] += 1
                dfs(v, new_mask)
                # no rollback needed for this global counting style

        dfs(0, 0)
        return ans
