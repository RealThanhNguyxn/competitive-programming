from collections import deque


class Solution:
    def kSimilarity(self, s1: str, s2: str) -> int:
        source = "".join(a for a, b in zip(s1, s2) if a != b)
        target = "".join(b for a, b in zip(s1, s2) if a != b)
        if not source:
            return 0
        queue = deque([source])
        seen = {source}
        steps = 0
        while queue:
            steps += 1
            for _ in range(len(queue)):
                current = queue.popleft()
                i = next(k for k in range(len(current)) if current[k] != target[k])
                for j in range(i + 1, len(current)):
                    if current[j] == target[i] and current[j] != target[j]:
                        chars = list(current)
                        chars[i], chars[j] = chars[j], chars[i]
                        following = "".join(chars)
                        if following == target:
                            return steps
                        if following not in seen:
                            seen.add(following)
                            queue.append(following)
                        if current[i] == target[j]:
                            break
        return steps

