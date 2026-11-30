class Solution:
    def canTransform(self, start: str, result: str) -> bool:
        start_pieces = [(char, i) for i, char in enumerate(start) if char != "X"]
        result_pieces = [(char, i) for i, char in enumerate(result) if char != "X"]
        if len(start_pieces) != len(result_pieces):
            return False
        for (start_char, start_index), (result_char, result_index) in zip(start_pieces, result_pieces):
            if start_char != result_char:
                return False
            if start_char == "L" and start_index < result_index:
                return False
            if start_char == "R" and start_index > result_index:
                return False
        return True

