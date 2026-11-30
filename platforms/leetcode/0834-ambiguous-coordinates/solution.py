class Solution:
    def ambiguousCoordinates(self, s: str) -> list[str]:
        digits = s[1:-1]
        answer = []
        for split in range(1, len(digits)):
            left = self.make_numbers(digits[:split])
            right = self.make_numbers(digits[split:])
            for first in left:
                for second in right:
                    answer.append(f"({first}, {second})")
        return answer

    def make_numbers(self, part: str) -> list[str]:
        results = []
        if len(part) == 1:
            return [part]
        if part[0] != "0":
            results.append(part)
        if part[-1] != "0":
            for i in range(1, len(part)):
                integer, fraction = part[:i], part[i:]
                if len(integer) > 1 and integer[0] == "0":
                    continue
                results.append(integer + "." + fraction)
        return results

