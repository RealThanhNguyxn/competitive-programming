const lengthLongestPath=t=>{const n={};let e=0;for(let h of t.split("\n")){const t=(h.match(/\t/g)||[]).length;n[t]=h.length-t+(n[t-1]||0),/\./.test(h)&&(e=Math.max(e,t+n[t]))}return e};
