'use strict';

const fs = require('fs');

const input = fs.readFileSync(0, 'utf8').trim().split(/\s+/).map(Number);

const a = [input[0], input[1], input[2]];
const b = [input[3], input[4], input[5]];

let alice = 0, bob = 0;
for (let i = 0; i < 3; i++) {
  if (a[i] > b[i]) alice++;
  else if (a[i] < b[i]) bob++;
}

process.stdout.write(`${alice} ${bob}`);
