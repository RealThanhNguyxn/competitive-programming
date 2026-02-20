'use strict';

const fs = require('fs');

const input = fs.readFileSync(0, 'utf-8').trim().split(/\s+/);

function main() {
    let idx = 0;
    const n = parseInt(input[idx++], 10);

    const values = [];
    const weights = [];

    for (let i = 0; i < n; i++) {
        values.push(parseFloat(input[idx++]));
    }

    for (let i = 0; i < n; i++) {
        weights.push(parseFloat(input[idx++]));
    }

    let sumWi = 0;
    let sumXiWi = 0;

    for (let i = 0; i < n; i++) {
        sumWi += weights[i];
        sumXiWi += values[i] * weights[i];
    }

    const weightedMean = sumXiWi / sumWi;

    console.log(weightedMean.toFixed(1));
}

main();
