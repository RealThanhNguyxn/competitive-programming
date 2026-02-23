/**************************😎**************************/
const splitMessage=(t,e)=>{let l=t.length,n=0;for(let r=1;r<=l;r++){if(n+=String(r).length,e*r-(n+String(r).length*r+3*r)>=l){let l=[],n=0;for(let g=1;g<=r;g++){let s=`<${g}/${r}>`,h=e-s.length,i=t.slice(n,n+h)+s;l.push(i),n+=h}return l}}return[]};
