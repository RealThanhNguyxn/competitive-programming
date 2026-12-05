# Binary Search Tree : Lowest Common Ancestor

[Original problem](https://www.hackerrank.com/challenges/binary-search-tree-lowest-common-ancestor)

- **Difficulty:** Easy

You are given pointer to the root of the binary search tree and two values $v1$ and $v2$. You need to return the lowest common ancestor ([LCA](https://en.wikipedia.org/wiki/Lowest_common_ancestor)) of $v1$ and $v2$ in the binary search tree.

![image](images/ba8e29935fea96b9ca64bcba45a22db420089b32347b8238d4d7fdf2639fbb0d.png)   
In the diagram above, the lowest common ancestor of the nodes $4$ and $6$ is the node $3$. Node $3$ is the lowest node which has nodes $4$ and $6$ as descendants.

**Function Description**

Complete the function *lca* in the editor below. It should return a pointer to the lowest common ancestor node of the two values given.

lca has the following parameters:   
- root: a pointer to the root node of a binary search tree   
- v1: a node.data value   
- v2: a node.data value

## Input Format

The first line contains an integer, $n$, the number of nodes in the tree.   
The second line contains $n$ space-separated integers representing $node.data$ values.   
The third line contains two space-separated integers, $v1$ and $v2$.

To use the test data, you will have to create the binary search tree yourself. Here on the platform, the tree will be created for you.

## Constraints

$1 \le n, node.data \le 25$   
$1 \le v1,v2 \le 25$   
$v1 \ne v2$   
The tree will contain nodes with *data* equal to $v1$ and $v2$.

## Output Format

Return the a pointer to the node that is the lowest common ancestor of $v1$ and $v2$.

## Sample Input

```
6
4 2 3 1 7 6
1 7
```

![image](images/dbb919a3ab2890996ec4ecafa1d839ff3b7bd45d21fb034d5cf80c1b93b84630.png)

[formula on the original problem](https://www.hackerrank.com/challenges/binary-search-tree-lowest-common-ancestor/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/binary-search-tree-lowest-common-ancestor/problem).

## Sample Output

[reference to node 4]

## Explanation

LCA of [formula on the original problem](https://www.hackerrank.com/challenges/binary-search-tree-lowest-common-ancestor/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/binary-search-tree-lowest-common-ancestor/problem) is [formula on the original problem](https://www.hackerrank.com/challenges/binary-search-tree-lowest-common-ancestor/problem), the root in this case.   
Return a pointer to the node.
