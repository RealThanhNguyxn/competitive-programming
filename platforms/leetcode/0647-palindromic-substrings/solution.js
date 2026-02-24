const countSubstrings=t=>{let n=0;const e=t.length;for(let o=0;o<2*e-1;++o){let r=o>>1,l=o+1>>1;for(;~r&&l<e&&t[r]==t[l];)++n,--r,++l}return n};
