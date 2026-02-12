/**************************😎**************************/
class SnapshotArray{constructor(t){this.snapId=0,this.map=new Map,this.edit=new Map}set(t,s){this.edit.set(t,s)}snap(){return this.map.set(this.snapId,this.edit),this.edit=new Map,this.snapId++}get(t,s){for(let e=s;e>=0;e--){const s=this.map.get(e);if(s.has(t))return s.get(t)}return 0}}
