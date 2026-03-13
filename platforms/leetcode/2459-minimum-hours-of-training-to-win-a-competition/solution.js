/**************************😎**************************/
const minNumberOfHours=(e,r,t,n)=>{let l=0;for(let o=0;o<t.length;o++)t[o]>=e?(l+=t[o]-e+1,e=1):e-=t[o],n[o]<r?r+=n[o]:(l+=n[o]-r+1,r+=n[o]+n[o]-r+1);return l};
