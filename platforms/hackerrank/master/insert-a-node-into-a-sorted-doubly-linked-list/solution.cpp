

/*
 * Complete the 'sortedInsert' function below.
 *
 * The function is expected to return an INTEGER_DOUBLY_LINKED_LIST.
 * The function accepts following parameters:
 *  1. INTEGER_DOUBLY_LINKED_LIST llist
 *  2. INTEGER data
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

DoublyLinkedListNode* sortedInsert(DoublyLinkedListNode* llist, int data) {
    DoublyLinkedListNode* newNode = new DoublyLinkedListNode(data);
    if (llist == nullptr) {
        return newNode;
    }
    if (data <= llist->data) {
        newNode->next = llist;
        llist->prev = newNode;
        return newNode;
    }
    DoublyLinkedListNode* cur = llist;
    while (cur->next != nullptr && cur->next->data < data) {
        cur = cur->next;
    }
    newNode->next = cur->next;
    if (cur->next != nullptr) {
        cur->next->prev = newNode;
    }
    cur->next = newNode;
    newNode->prev = cur;
    return llist;

}

