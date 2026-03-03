const deserialize=e=>{let r=JSON.parse(e);return dfs(r)},dfs=e=>{if(Number.isInteger(e))return new NestedInteger(e);let r=new NestedInteger;for(const t of e)r.add(dfs(t));return r};
