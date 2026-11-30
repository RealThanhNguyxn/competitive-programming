class Solution:
    def loudAndRich(self, richer: list[list[int]], quiet: list[int]) -> list[int]:
        n = len(quiet)
        graph = [[] for _ in range(n)]
        for a, b in richer:
            graph[b].append(a)
        answer = [-1] * n

        def quietest(person: int) -> int:
            if answer[person] != -1:
                return answer[person]
            best = person
            for richer_person in graph[person]:
                candidate = quietest(richer_person)
                if quiet[candidate] < quiet[best]:
                    best = candidate
            answer[person] = best
            return best

        return [quietest(person) for person in range(n)]

