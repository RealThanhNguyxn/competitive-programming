'use strict';

const fs = require('fs');

const input = fs.readFileSync(0, 'utf8').trimEnd().split('\n');
let idx = 0;

const n = parseInt(input[idx++], 10);
const phoneBook = new Map();

for (let i = 0; i < n; i++) {
  const [name, num] = input[idx++].trim().split(/\s+/);
    phoneBook.set(name, num);
    }
    
    let out = [];
    while (idx < input.length) {
      const q = input[idx++].trim();
        if (q.length === 0) continue;
        
          if (phoneBook.has(q)) out.push(`${q}=${phoneBook.get(q)}`);
            else out.push('Not found');
            }
            
            process.stdout.write(out.join('\n'));
