from bisect import bisect_left, bisect_right


class Solution:
    def countSubTrees(self, n: int, edges: list[list[int]], labels: str) -> list[int]:
        graph = [[] for _ in range(n)]
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)
        tin = [0] * n
        tout = [0] * n
        timer = 0
        stack = [(0, -1, 0)]
        while stack:
            node, parent, state = stack.pop()
            if state == 0:
                tin[node] = timer
                timer += 1
                stack.append((node, parent, 1))
                for neighbor in graph[node]:
                    if neighbor != parent:
                        stack.append((neighbor, node, 0))
            else:
                tout[node] = timer - 1
        label_times = [[] for _ in range(26)]
        for node in range(n):
            label_times[ord(labels[node]) - 97].append(tin[node])
        for times in label_times:
            times.sort()
        answer = [0] * n
        for node in range(n):
            times = label_times[ord(labels[node]) - 97]
            answer[node] = bisect_right(times, tout[node]) - bisect_left(times, tin[node])
        return answer

