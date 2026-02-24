/**************************😎**************************/
const validSubarraySize=(t,n)=>{const e=t.length,r=[];for(let l=0;l<=e;l++){const o=l<e?t[l]:0;for(;r.length>0&&t[r[r.length-1]]>o;){const e=t[r.pop()],o=0===r.length?l:l-r[r.length-1]-1;if(e>n/o)return o}r.push(l)}return-1};
