class Solution:
    def findRelativeRanks(self, score: list[int]) -> list[str]:
        medals = ["Gold Medal", "Silver Medal", "Bronze Medal"]
        order = sorted(range(len(score)), key=lambda i: score[i], reverse=True)
        answer = [""] * len(score)

        for rank, index in enumerate(order):
            if rank < 3:
                answer[index] = medals[rank]
            else:
                answer[index] = str(rank + 1)

        return answer
