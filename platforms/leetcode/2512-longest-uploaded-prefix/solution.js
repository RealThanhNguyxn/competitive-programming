/**************************😎**************************/
const LUPrefix=function(t){let i=new Array(t).fill(0);this.q=i,this.f=0};LUPrefix.prototype.upload=function(t){this.q[t-1]=1},LUPrefix.prototype.longest=function(){for(;this.q[this.f]&&this.f<this.q.length;)this.f+=1;return this.f};
