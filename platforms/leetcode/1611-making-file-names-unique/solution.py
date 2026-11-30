class Solution:
    def getFolderNames(self, names: list[str]) -> list[str]:
        used = {}
        answer = []
        for name in names:
            if name not in used:
                used[name] = 1
                answer.append(name)
            else:
                k = used[name]
                while f"{name}({k})" in used:
                    k += 1
                new_name = f"{name}({k})"
                used[name] = k + 1
                used[new_name] = 1
                answer.append(new_name)
        return answer

