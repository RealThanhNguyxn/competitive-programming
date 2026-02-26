/*
// Definition for a Node.
class Node {
    public int val;
    public Node prev;
    public Node next;
    public Node child;
};
*/

class Solution {
    public Node flatten(Node head) {
        Node t = head;
        while(t != null){
            if(t.child != null){
                Node next = t.next;
                Node tail = dfs(t, t.child);
                tail.next = next;
                if(next != null) next.prev = tail;
                t = tail;    
            }
            t = t.next;
        }
        return head;
    }

    public Node dfs(Node par, Node child){
        par.next = child;
        child.prev = par;
        par.child = null;

        Node t = child;
        while(t.next != null){
            if(t.child != null){
                Node next = t.next;
                Node tail = dfs(t, t.child);
                tail.next = next;
                if(next != null) next.prev = tail;
                t = tail;    
            }
            t = t.next;
        }
        if(t.child != null){
            Node next = t.next;
            Node tail = dfs(t, t.child);
            tail.next = next;
            if(next != null) next.prev = tail;
            t = tail;    
        }
        return t;
    }
}
