

/*
 * Complete the 'reversePrint' function below.
 *
 * The function accepts INTEGER_SINGLY_LINKED_LIST llist as parameter.
 */

/*
 * For your reference:
 *
 * SinglyLinkedListNode {
 *     int data;
 *     SinglyLinkedListNode* next;
 * };
 *
 */

void reversePrint(SinglyLinkedListNode* llist) {
    vector<int> values;
    SinglyLinkedListNode* cur = llist;
    while (cur != nullptr) {
        values.push_back(cur->data);
        cur = cur->next;
    }
    for (int i = (int)values.size() - 1; i >= 0; i--) {
        cout << values[i] << endl;
    }

}

