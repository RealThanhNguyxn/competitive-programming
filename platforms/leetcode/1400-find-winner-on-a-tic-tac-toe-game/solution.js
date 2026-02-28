/**
 * @param {number[][]} moves
 * @return {string}
 */
var tictactoe = function (moves) {
    let A = [];
    let B = [];
    for (let i = 0; i < moves.length; i++) {
        if (i % 2 == 0) {
            A.push(moves[i])
        } else {
            B.push(moves[i])
        }
    }
    const wins = [[1, 2, 3], [4, 5, 6], [7, 8, 9], [1, 4, 7], [2, 5, 8], [3, 6, 9], [1, 5, 9], [3, 5, 7]];
    // check if anyone wins
    if (A.length >= 3) {
        A = A.map(move => 3 * move[0] + move[1] + 1)
        for (let win of wins) {
            const [x, y, z] = win;
            if (A.includes(x) && A.includes(y) && A.includes(z)) {
                return 'A'
            }
        }
    }

    if (B.length >= 3) {
        B = B.map(move => 3 * move[0] + move[1] + 1)
        for (let win of wins) {
            const [x, y, z] = win;
            if (B.includes(x) && B.includes(y) && B.includes(z)) {
                return 'B'
            }
        }
    }
    //otherwise check if any pending moves left
    if (moves.length < 9) {
        return 'Pending'
    }
    // otherwise return draw
    return 'Draw'
};
