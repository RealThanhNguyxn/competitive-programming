class Solution:
    def maxDistance(self, position: list[int], m: int) -> int:
        position.sort()

        def can_place(distance):
            count = 1
            last = position[0]
            for x in position[1:]:
                if x - last >= distance:
                    count += 1
                    last = x
                    if count == m:
                        return True
            return count >= m

        low = 1
        high = (position[-1] - position[0]) // (m - 1) + 1
        while low < high:
            mid = (low + high) // 2
            if can_place(mid):
                low = mid + 1
            else:
                high = mid
        return low - 1

