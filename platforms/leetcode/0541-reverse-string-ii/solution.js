const reverseStr=(e,r)=>{if(r>e.length)return e.split("").reverse().join("");const t=e.split("");for(let s=0;s<e.length;s+=2*r){const e=t.splice(s,r).reverse();t.splice(s,0,...e)}return t.join("")};
