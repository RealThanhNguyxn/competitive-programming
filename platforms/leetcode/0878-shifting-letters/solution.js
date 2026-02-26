const alf="abcdefghijklmnopqrstuvwxyz",shiftingLetters=(e,f)=>(f.reduceRight(((e,i,t)=>f[t]+=e),0),[...e].map(((e,i)=>alf[(alf.indexOf(e)+f[i])%26])).join(""));
