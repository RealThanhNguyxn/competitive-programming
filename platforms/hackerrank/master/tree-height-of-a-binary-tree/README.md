# Tree: Height of a Binary Tree

[Original problem](https://www.hackerrank.com/challenges/tree-height-of-a-binary-tree)

- **Difficulty:** Easy

The height of a binary tree is the number of edges between the tree's root and its furthest leaf. For example, the following binary tree is of height $2$:

![image](images/8c316cad2e5baeaf43f13b6b4faa8461a90e841dfc5d5ef428cb690f857394f5.png)   
**Function Description**

Complete the *getHeight* or *height* function in the editor. It must return the height of a binary tree as an integer.

getHeight or height has the following parameter(s):

* *root*: a reference to the root of a binary tree.

**Note** -The Height of binary tree with single node is taken as zero.

## Input Format

The first line contains an integer $n$, the number of nodes in the tree.   
Next line contains $n$ space separated integer where $i$th integer denotes node[i].data.

**Note**: Node values are inserted into a binary search tree before a reference to the tree's root node is passed to your function. In a binary search tree, all nodes on the left branch of a node are less than the node value. All values on the right branch are greater than the node value.

## Constraints

$1 \le node.data[i] \le 20$   
$1 \le n \le 20$

## Output Format

Your function should return a single integer denoting the height of the binary tree.

## Sample Input

![image](images/e21f353e443432109ffccb97a98a56c9c2610b4adae4b3e3c3e02b9a091a997e.png)

## Sample Output

```
3
```

## Explanation

The longest root-to-leaf path is shown below:

![image](images/1f913d3e304754e4b69b72f9e27c72c8a0fece526a73ebbf171712c7da81090f.png)

There are [formula on the original problem](https://www.hackerrank.com/challenges/tree-height-of-a-binary-tree/problem) nodes in this path that are connected by [formula on the original problem](https://www.hackerrank.com/challenges/tree-height-of-a-binary-tree/problem) edges, meaning our binary tree's [formula on the original problem](https://www.hackerrank.com/challenges/tree-height-of-a-binary-tree/problem).
