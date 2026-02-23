class Solution(object):
    def kthLargestValue(self, matrix, k):
        """
        :type matrix: List[List[int]]
        :type k: int
        :rtype: int
        """
        m, n = len(matrix), len(matrix[0])
        prefix = [[0] * n for _ in range(m)]
        prefix[0][0] = matrix[0][0]
        
        for j in range(1, n):
            prefix[0][j] = prefix[0][j-1] ^ matrix[0][j]
        
        for i in range(1, m):
            prefix[i][0] = prefix[i-1][0] ^ matrix[i][0]
        
        for i in range(1, m):
            for j in range(1, n):
                prefix[i][j] = matrix[i][j] ^ prefix[i-1][j] ^ prefix[i][j-1] ^ prefix[i-1][j-1]
        
        xor_values = []
        for row in prefix:
            xor_values.extend(row)
        
        xor_values.sort(reverse=True)
        return xor_values[k-1]
