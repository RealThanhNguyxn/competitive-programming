class Solution:
    def numberOfLines(self, widths: list[int], s: str) -> list[int]:
        lines = 1
        width = 0
        for char in s:
            letter_width = widths[ord(char) - 97]
            if width + letter_width > 100:
                lines += 1
                width = letter_width
            else:
                width += letter_width
        return [lines, width]

