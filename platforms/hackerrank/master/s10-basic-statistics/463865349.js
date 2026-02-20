'use strict';

const fs = require('fs');

const input = fs.readFileSync(0, 'utf-8').trim().split(/\s+/);

function main() {
    let idx = 0;
    const n = parseInt(input[idx++], 10);
    const arr = [];

    for (let i = 0; i < n; i++) {
        arr.push(parseInt(input[idx++], 10));
    }

    arr.sort((a, b) => a - b);

    const sum = arr.reduce((a, v) => a + v, 0);
    const mean = sum / n;
    console.log(mean.toFixed(1));

    let median;
    const mid = Math.floor(n / 2);
    if (n % 2 === 1) {
        median = arr[mid];
    } else {
        median = (arr[mid - 1] + arr[mid]) / 2;
    }
    console.log(median.toFixed(1));

    const freq = {};
    let maxCount = 0;
    let modeVal = arr[0];

    for (let v of arr) {
        freq[v] = (freq[v] || 0) + 1;
        if (freq[v] > maxCount) {
            maxCount = freq[v];
            modeVal = v;
        }
    }

    console.log(modeVal);
}

main();
