/**************************😎**************************/
const findLatestStep=(t,l)=>{let e=t.length,r=Array(e+2).fill(0),f=Array(e+2).fill(0),n=-1;for(let a=0;a<e;a++){let e=t[a],i=r[e-1],o=r[e+1],s=i+o+1;r[e]=r[e-i]=r[e+o]=s,f[i]-=1,f[o]-=1,f[s]+=1,f[l]&&(n=a+1)}return n};
