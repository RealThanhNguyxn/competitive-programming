/**************************😎**************************/
const minimumOperations=t=>{let e=!1,n=!1,r=0,i=0;for(let l=t.length-1;l>-1;l--){if(e&&("2"==t[l]||"7"==t[l]))return r;if(n&&("0"==t[l]||"5"==t[l]))return i;"0"==t[l]?(n=!0,r++):"5"!=t[l]||e?(r++,i++):(e=!0,i++)}return n?t.length-1:t.length};
