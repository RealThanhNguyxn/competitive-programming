/**************************😎**************************/
const findSolution=(o,t)=>{const n=[];for(let f=1;f<=t;f++)for(let r=1;r<=t;r++)o.f(f,r)===t&&n.push([f,r]);return n};
