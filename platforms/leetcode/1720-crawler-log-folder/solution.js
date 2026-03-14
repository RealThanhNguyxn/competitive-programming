const minOperations=e=>{let n=[];for(let t=0;t<e.length;t++)if("../"===e[t])n.pop();else{if("./"===e[t])continue;n.push(e[t])}return n.length};
