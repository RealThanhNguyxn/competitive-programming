class Solution :
    boardSize = 50
    knightMoves = (
        (1, 2), (1, -2), (-1, 2), (-1, -2),
        (2, 1), (2, -1), (-2, 1), (-2, -1)
    )
    def BFSDistances( self, startRow, startColumn ) :
        queue = [(startRow, startColumn)] + [ [0, 0] for _2 in range(self.boardSize**2 - 1)]
        queueHead = 0
        queueTail = 1
        boardDist = [[-1] * (self.boardSize) for _2 in range(self.boardSize)]
        boardDist[startRow][startColumn] = 0
        while queueHead < queueTail :
            current = queue[queueHead]
            queueHead += 1
            row, column = current
            distance = boardDist[row][column]
            for knightMove in self.knightMoves :
                newRow = row + knightMove[0]
                newColumn = column + knightMove[1]
                if 0 <= newRow < self.boardSize and 0 <= newColumn < self.boardSize and boardDist[newRow][newColumn] == -1 :
                    boardDist[newRow][newColumn] = distance + 1
                    queue[queueTail][0] = newRow
                    queue[queueTail][1] = newColumn
                    queueTail += 1
        return boardDist
    
    def Solve( self, mask, lastIndex, memoization, distances, pawnCount ) :
        if mask == 0 :
            return 0
        if memoization[mask][lastIndex] != -1 :
            return memoization[mask][lastIndex]
        isAlice = not ((pawnCount - bin(mask).count('1')) & 1)
        bestValue = -1 if isAlice else 88888
        for index in range(pawnCount) :
            if (mask & (1 << index)) == 0 :
                continue
            value = distances[lastIndex][index] + self.Solve(mask ^ (1 << index), index, memoization, distances, pawnCount)
            bestValue = (max if isAlice else min)(bestValue, value)
        memoization[mask][lastIndex] = bestValue
        return bestValue

    def maxMoves( self, kx : int, ky : int, positions : List[List[int]] ) -> int :
        memoization = [[-1] * (len(positions) + 1) for _2 in range(1 << len(positions))]
        distances = [[0] * 16 for _2 in range(16)]
        for index in range(len(positions)) :
            boardDist = self.BFSDistances(positions[index][0], positions[index][1])
            for jndex in range(len(positions)) :
                distances[index][jndex] = boardDist[positions[jndex][0]][positions[jndex][1]]
            distances[index][len(positions)] = boardDist[kx][ky]
        boardDist = self.BFSDistances(kx, ky)
        for jndex in range(len(positions)) :
            distances[len(positions)][jndex] = boardDist[positions[jndex][0]][positions[jndex][1]]
        distances[len(positions)][len(positions)] = 0
        return self.Solve((1 << len(positions)) - 1, len(positions), memoization, distances, len(positions))
