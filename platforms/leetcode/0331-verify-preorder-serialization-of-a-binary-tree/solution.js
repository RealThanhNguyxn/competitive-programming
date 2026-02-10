const isValidSerialization=i=>{let t=1;for(const r of i.split(",")){if(!(t>0))return!1;"#"===r?--t:++t}return t<1};
