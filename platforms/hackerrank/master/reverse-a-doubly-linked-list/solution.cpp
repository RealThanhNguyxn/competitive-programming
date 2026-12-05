

/*
 * Complete the 'reverse' function below.
 *
 * The function is expected to return an INTEGER_DOUBLY_LINKED_LIST.
 * The function accepts INTEGER_DOUBLY_LINKED_LIST llist as parameter.
 */

/*
 * For your reference:
 *
 * DoublyLinkedListNode {
 *     int data;
 *     DoublyLinkedListNode* next;
 *     DoublyLinkedListNode* prev;
 * };
 *
 */

DoublyLinkedListNode* reverse(DoublyLinkedListNode* llist) {
    DoublyLinkedListNode* cur = llist;
    DoublyLinkedListNode* newHead = llist;
    while (cur != nullptr) {
        DoublyLinkedListNode* nxt = cur->next;
        cur->next = cur->prev;
        cur->prev = nxt;
        newHead = cur;
        cur = nxt;
    }
    return newHead;

}

