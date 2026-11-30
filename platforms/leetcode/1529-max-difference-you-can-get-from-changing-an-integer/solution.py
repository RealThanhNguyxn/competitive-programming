class Solution:
    def maxDiff(self, num: int) -> int:
        s = str(num)
        max_val = num
        for ch in s:
            if ch != "9":
                max_val = int(s.replace(ch, "9"))
                break
        min_val = num
        if s[0] != "1":
            min_val = int(s.replace(s[0], "1"))
        else:
            for ch in s[1:]:
                if ch != "0" and ch != "1":
                    min_val = int(s.replace(ch, "0"))
                    break
        return max_val - min_val
