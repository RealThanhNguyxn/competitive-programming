class Solution:
    def minCharacters(self, a: str, b: str) -> int:
        count_a = [0] * 26
        count_b = [0] * 26
        for ch in a:
            count_a[ord(ch) - 97] += 1
        for ch in b:
            count_b[ord(ch) - 97] += 1
        prefix_a = [0] * 26
        prefix_b = [0] * 26
        running_a = 0
        running_b = 0
        for i in range(26):
            running_a += count_a[i]
            running_b += count_b[i]
            prefix_a[i] = running_a
            prefix_b[i] = running_b
        answer = len(a) + len(b)
        for i in range(25):
            cost_a_less = len(a) - prefix_a[i] + prefix_b[i]
            cost_b_less = len(b) - prefix_b[i] + prefix_a[i]
            if cost_a_less < answer:
                answer = cost_a_less
            if cost_b_less < answer:
                answer = cost_b_less
        for i in range(26):
            cost_same = len(a) + len(b) - count_a[i] - count_b[i]
            if cost_same < answer:
                answer = cost_same
        return answer
