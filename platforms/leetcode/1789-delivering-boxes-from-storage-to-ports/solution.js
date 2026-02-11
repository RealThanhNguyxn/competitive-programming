/**************************😎**************************/
const boxDelivering=(e,l,t,n)=>{const r=Array(e.length+1).fill(0);let o=0,g=0;for(let l=0;l<e.length;l++){for(t--,n-=e[l][1],l>0&&e[l][0]!==e[l-1][0]&&g++;t<0||n<0||o<l&&r[o+1]===r[o];)t++,n+=e[o++][1],e[o][0]!==e[o-1][0]&&g--;r[l+1]=g+2+r[o]}return r[e.length]};
