'use strict';

const fs = require('fs');

const input = fs.readFileSync(0, 'utf8').trim().split(/\s+/).map(Number);
let idx = 0;

const n = input[idx++] || 0;
let sum = 0;

for (let i = 0; i < n; i++) {
  sum += input[idx++] || 0;
}

process.stdout.write(String(sum));
