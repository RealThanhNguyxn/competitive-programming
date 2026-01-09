"use strict";

const fs = require("fs");

const lines = fs.readFileSync(0, "utf8").trimEnd().split("\n");
const t = parseInt(lines[0].trim(), 10);

let res = [];
for (let i = 1; i <= t; i++) {
  const s = (lines[i] ?? "").trimEnd();
    let even = "";
      let odd = "";
        for (let j = 0; j < s.length; j++) {
            if (j % 2 === 0) even += s[j];
                else odd += s[j];
                  }
                    res.push(even + " " + odd);
                    }
                    
                    process.stdout.write(res.join("\n"));
