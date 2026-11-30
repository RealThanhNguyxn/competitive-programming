class Solution:
    def splitIntoFibonacci(self, num: str) -> list[int]:
        n = len(num)
        limit = 2 ** 31
        for i in range(1, min(11, n - 1)):
            if i > 1 and num[0] == "0":
                break
            first = int(num[:i])
            if first >= limit:
                break
            for j in range(1, min(11, n - i)):
                if j > 1 and num[i] == "0":
                    break
                second = int(num[i:i + j])
                if second >= limit:
                    break
                sequence = [first, second]
                pos = i + j
                while pos < n:
                    following = sequence[-2] + sequence[-1]
                    if following >= limit:
                        break
                    text = str(following)
                    if not num.startswith(text, pos):
                        break
                    sequence.append(following)
                    pos += len(text)
                if pos == n and len(sequence) >= 3:
                    return sequence
        return []

