class Solution:
    def pathInZigZagTree(self, label: int) -> list[int]:
        path = []
        depth = label.bit_length() - 1
        while label > 0:
            path.append(label)
            start = 1 << depth
            end = (1 << (depth + 1)) - 1
            label = (start + end - label) // 2
            depth -= 1
        return path[::-1]

