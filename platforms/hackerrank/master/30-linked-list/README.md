# Day 15: Linked List

[Original problem](https://www.hackerrank.com/challenges/30-linked-list)

- **Difficulty:** Easy

**Objective**   
Today we will work with a *Linked List*. Check out the [Tutorial](https://www.hackerrank.com/challenges/30-linked-list/tutorial) tab for learning materials and an instructional video.

---

A *Node* class is provided for you in the editor. A *Node* object has an integer data field, $data$, and a *Node* instance pointer, $next$, pointing to another node (i.e.: the next node in the list).

A *Node insert* function is also declared in your editor. It has two parameters: a pointer, $head$, pointing to the first node of a linked list, and an integer, $data$, that must be added to the end of the list as a new *Node* object.

**Task**   
Complete the *insert* function in your editor so that it creates a new *Node* (pass $data$ as the *Node* constructor argument) and inserts it at the tail of the linked list referenced by the $head$ parameter. Once the new node is added, return the reference to the $head$ node.

**Note:** The $head$ argument is *null* for an empty list.

## Input Format

The first line contains *T*, the number of elements to insert.   
Each of the next $T$ lines contains an integer to insert at the end of the list.

## Output Format

Return a reference to the $head$ node of the linked list.

## Sample Input

```
STDIN   Function
-----   --------
4       T = 4
2       first data = 2
3
4
1       fourth data = 1
```

## Sample Output

```
2 3 4 1
```

## Explanation

[formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem), so your method will insert [formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem) nodes into an initially empty list.   
First the code returns a new node that contains the data value [formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem) as the [formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem) of the list. Then create and insert nodes [formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem), [formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem), and [formula on the original problem](https://www.hackerrank.com/challenges/30-linked-list/problem) at the tail of the list.

![](images/1f744911ad8b7d5b3780fd43958101d4f08d743782fb90b08ae5f8ed47e6cfff.png "LinkedListExplanation.png")
