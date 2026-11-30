class Solution:
    def maximumGain(self, s: str, x: int, y: int) -> int:
        if x >= y:
            first, second = "ab", "ba"
            high, low = x, y
        else:
            first, second = "ba", "ab"
            high, low = y, x
        total = 0
        for pattern, points in ((first, high), (second, low)):
            stack = []
            count = 0
            for ch in s:
                if ch == pattern[1] and stack and stack[-1] == pattern[0]:
                    stack.pop()
                    count += 1
                else:
                    stack.append(ch)
            total += count * points
            s = "".join(stack)
        return total
