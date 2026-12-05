'use strict';

const fs = require('fs');

const data = fs.readFileSync(0, 'utf8').trim().split(/\s+/);
let idx = 0;

const n = Number(data[idx++]);
let sum = 0n;

for (let i = 0; i < n; i++) {
  sum += BigInt(data[idx++]);
}

process.stdout.write(String(sum));
