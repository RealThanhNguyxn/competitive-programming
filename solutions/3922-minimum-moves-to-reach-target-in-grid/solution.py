class Solution(object):
    def minMoves(self, sx, sy, tx, ty):
        """
        :type sx: int
        :type sy: int
        :type tx: int
        :type ty: int
        :rtype: int
        """
        count = 0

        while tx > sx or ty > sy:
            if sx == 0 and sy == 0:
                return -1
            
            if (tx == 0 and ty%2 != 0) or  (tx%2 != 0 and ty == 0):
                return -1
            if tx > ty:
                if tx >= 2 * ty and tx%2 != 0:
                    return -1

                elif tx >= 2 * ty:
                    tx //= 2
                
                else:
                    tx -= ty
            
            elif tx == ty:
                if tx-ty == sx:
                    tx-=ty
                elif ty-tx == sy:
                    ty-=tx
                else:
                    tx-=ty

            else:
                if ty >= 2 * tx and ty%2 != 0:
                    return -1
                elif ty >= 2 * tx:
                    ty //= 2
                else:
                    ty -= tx
            count += 1
            if tx < sx or ty < sy:
                return -1

        if tx == sx and ty == sy:
            return count
        return -1
