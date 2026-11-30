import math


class Solution:
    def numPoints(self, darts: list[list[int]], r: int) -> int:
        n = len(darts)
        answer = 1
        r_squared = r * r
        for i in range(n):
            xi, yi = darts[i]
            count = 0
            for x, y in darts:
                if (x - xi) ** 2 + (y - yi) ** 2 <= r_squared:
                    count += 1
            answer = max(answer, count)
        for i in range(n):
            xi, yi = darts[i]
            for j in range(i + 1, n):
                xj, yj = darts[j]
                dx = xj - xi
                dy = yj - yi
                dist_squared = dx * dx + dy * dy
                if dist_squared > 4 * r_squared:
                    continue
                dist = math.sqrt(dist_squared)
                mid_x = (xi + xj) / 2
                mid_y = (yi + yj) / 2
                h = math.sqrt(r_squared - dist_squared / 4)
                ux = -dy / dist
                uy = dx / dist
                for sign in (1, -1):
                    cx = mid_x + sign * h * ux
                    cy = mid_y + sign * h * uy
                    count = 0
                    for x, y in darts:
                        if math.hypot(x - cx, y - cy) <= r + 1e-9:
                            count += 1
                    answer = max(answer, count)
        return answer

