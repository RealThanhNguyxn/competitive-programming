/**************************😎**************************/
const maxSubarraySum=t=>{const e=(t,e)=>t<=e?t:e;let a=t[0],n=t[0],r=0,s=new Map,o=0;for(let l=1;l<t.length;l++){const u=t[l];s.set(u,(s.has(u)?e(s.get(u),r):r)+u),o=e(o,s.get(u)),r=e(r,a),a+=t[l],c=n,g=a-e(r,o),n=c>=g?c:g}var c,g;return n};
