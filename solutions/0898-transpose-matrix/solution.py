class Solution:
    def transpose(self, matrix: List[List[int]]) -> List[List[int]]:
        res=[]
        for n in range(len(matrix[0])):
            l=[]
            for m in range(len(matrix)):
                l.append(matrix[m][n])
            res.append(l)
        return res

