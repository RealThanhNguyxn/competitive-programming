/**************************😎**************************/
function Solution(t,e){let n=[],o=new Set(e),r=t-o.size,s=new Map;for(let e=r;e<t;e++)o.has(e)||n.push(e);let u=0;for(const t of o)t<r&&(s.set(t,n[u]),u++);return{pick:function(){let t=function(t){return parseInt(Math.random()*t)+1}(r)-1;return s.has(t)?s.get(t):t}}};
