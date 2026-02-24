class Solution:
    def xorAfterQueries(self, nums: list[int], queries: list[list[int]]) -> int:
        n = len(nums)
        B = int(n ** 0.5) + 1
        groups = defaultdict(list)
        large = []
        for l, r, k, v in queries:
            if k <= B:
                groups[(k, l % k)].append((l, r, v))
            else:
                large.append((l, r, k, v))
        for (k, rem), qs in groups.items():
            start = rem
            m = (n - 1 - start) // k + 1
            diff = [1] * (m + 1)
            for l, r, v in qs:
                s, e = (l - start) // k, (r - start) // k
                diff[s] = (diff[s] * v) % (10**9+7)
                diff[e + 1] = (diff[e + 1] * pow(v, 10**9+7 - 2, 10**9+7)) % (10**9+7)
            curr, pos = 1, start
            for t in range(m):
                curr = (curr * diff[t]) % (10**9+7)
                nums[pos] = (nums[pos] * curr) % (10**9+7)
                pos += k
        for l, r, k, v in large:
            i = l
            while i <= r:
                nums[i] = (nums[i] * v) % (10**9+7)
                i += k
        xor = 0
        for a in nums:
            xor ^= a
        return xor
