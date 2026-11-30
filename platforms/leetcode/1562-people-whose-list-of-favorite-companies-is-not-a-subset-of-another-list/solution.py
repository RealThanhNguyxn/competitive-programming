class Solution:
    def peopleIndexes(self, favoriteCompanies: list[list[str]]) -> list[int]:
        sets = [set(companies) for companies in favoriteCompanies]
        answer = []
        for i, current in enumerate(sets):
            if not any(i != j and current <= other for j, other in enumerate(sets)):
                answer.append(i)
        return answer

