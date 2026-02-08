const binaryTreePaths=t=>{let r=[];return function t(e,i){if(!e)return;if(!e.left&&!e.right)return void r.push(i+e.val);t(e.left,i+e.val+"->"),t(e.right,i+e.val+"->")}(t,""),r};
