const rotate=t=>t.substring(1)+t[0],orderlyQueue=(t,r)=>{if(r>1)return t.split("").sort().join("");let e=rotate(t),o=t;for(;e!==t;)o>e&&(o=e),e=rotate(e);return o};
