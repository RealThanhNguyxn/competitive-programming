class Solution:
    def beautifulNumbers(self, l: int, r: int) -> int:
        def count(x):
            if x < 1:
                return 0
            digits = [int(ch) for ch in str(x)]
            n = len(digits)
            
            @lru_cache(maxsize=None)
            def dp(pos, tight, started, has_zero, s, p):
                if pos == n:
                    if not started:
                        return 0
                    if has_zero:
                        return 1
                    return 1 if (p % s == 0) else 0

                ans = 0
                limit = digits[pos] if tight else 9
                
                if started and has_zero and not tight:
                    return 10 ** (n - pos)
                
                for d in range(0, limit + 1):
                    new_tight = tight and (d == limit)
                    if not started:
                        if d == 0:
                            ans += dp(pos + 1, new_tight, False, False, 0, 1)
                        else:
                            ans += dp(pos + 1, new_tight, True, False, d, d)
                    else:
                        if has_zero:
                            ans += dp(pos + 1, new_tight, True, True, s + d, 0)
                        else:
                            if d == 0:
                                ans += dp(pos + 1, new_tight, True, True, s, 0)
                            else:
                                ans += dp(pos + 1, new_tight, True, False, s + d, p * d)
                return ans
            
            return dp(0, True, False, False, 0, 1)
        
        return count(r) - count(l - 1)
