/**
 * @param {number[][]} graph
 * @return {number}
 */
var catMouseGame = function(graph) {
    
    const n = graph.length;
    const DRAW = 0, MOUSE = 1, CAT = 2;

    // result[mouse][cat][turn] = outcome
    const result = Array.from({ length: n }, () =>
        Array.from({ length: n }, () => Array(2).fill(DRAW))
    );

    // degree[mouse][cat][turn] = number of moves from this state
    const degree = Array.from({ length: n }, () =>
        Array.from({ length: n }, () => Array(2).fill(0))
    );

    for (let m = 0; m < n; m++) {
        for (let c = 0; c < n; c++) {
            degree[m][c][0] = graph[m].length; // mouse moves
            degree[m][c][1] = graph[c].filter(x => x !== 0).length; // cat moves (cannot go to hole)
        }
    }

    const queue = [];

    // terminal states
    for (let i = 0; i < n; i++) {
        for (let t = 0; t < 2; t++) {
            if (i !== 0) {
                result[0][i][t] = MOUSE;
                queue.push([0, i, t, MOUSE]);
            }
            if (i !== 0) {
                result[i][i][t] = CAT;
                queue.push([i, i, t, CAT]);
            }
        }
    }

    const parents = (m, c, t) => {
        const prevTurn = 1 - t;
        const res = [];
        if (prevTurn === 0) {
            // mouse moved previously
            for (const pm of graph[m]) {
                res.push([pm, c, prevTurn]);
            }
        } else {
            // cat moved previously
            for (const pc of graph[c]) {
                if (pc === 0) continue;
                res.push([m, pc, prevTurn]);
            }
        }
        return res;
    };

    while (queue.length) {
        const [m, c, t, winner] = queue.shift();
        for (const [pm, pc, pt] of parents(m, c, t)) {
            if (result[pm][pc][pt] !== DRAW) continue;
            if (winner === MOUSE && pt === 0) {
                result[pm][pc][pt] = MOUSE;
                queue.push([pm, pc, pt, MOUSE]);
            } else if (winner === CAT && pt === 1) {
                result[pm][pc][pt] = CAT;
                queue.push([pm, pc, pt, CAT]);
            } else {
                degree[pm][pc][pt]--;
                if (degree[pm][pc][pt] === 0) {
                    result[pm][pc][pt] = winner;
                    queue.push([pm, pc, pt, winner]);
                }
            }
        }
    }

    return result[1][2][0];
};
