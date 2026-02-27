class AllOne {
private:
    struct Node {
        int cnt;
        unordered_set<string> keys;
        Node* prev;
        Node* next;
        Node(int c): cnt(c), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    unordered_map<string, Node*> keyNode;

    void insertAfter(Node* node, Node* newNode) {
        newNode->prev = node;
        newNode->next = node->next;
        node->next->prev = newNode;
        node->next = newNode;
    }

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        delete node;
    }

public:
    AllOne() {
        head = new Node(0);
        tail = new Node(0);
        head->next = tail;
        tail->prev = head;
    }
    
    void inc(string key) {
        if (!keyNode.count(key)) {
            // new key: count 1
            if (head->next->cnt == 1)
                head->next->keys.insert(key), keyNode[key] = head->next;
            else {
                Node* newNode = new Node(1);
                newNode->keys.insert(key);
                insertAfter(head, newNode);
                keyNode[key] = newNode;
            }
        }
        else {
            Node* cur = keyNode[key];
            Node* nxt = cur->next;
            int newCount = cur->cnt + 1;

            // move key to next bucket
            if (nxt->cnt == newCount) {
                nxt->keys.insert(key);
                keyNode[key] = nxt;
            }
            else {
                Node* newNode = new Node(newCount);
                newNode->keys.insert(key);
                insertAfter(cur, newNode);
                keyNode[key] = newNode;
            }

            // remove from old bucket
            cur->keys.erase(key);
            if (cur->keys.empty())
                removeNode(cur);
        }
    }
    
    void dec(string key) {
        if (!keyNode.count(key)) return;
        
        Node* cur = keyNode[key];
        if (cur->cnt == 1) {
            // remove key entirely
            keyNode.erase(key);
            cur->keys.erase(key);
            if (cur->keys.empty())
                removeNode(cur);
            return;
        }
        
        int newCount = cur->cnt - 1;
        Node* prv = cur->prev;
        
        // move key to previous bucket
        if (prv->cnt == newCount) {
            prv->keys.insert(key);
            keyNode[key] = prv;
        }
        else {
            Node* newNode = new Node(newCount);
            newNode->keys.insert(key);
            insertAfter(prv, newNode);
            keyNode[key] = newNode;
        }
        
        // remove from current
        cur->keys.erase(key);
        if (cur->keys.empty())
            removeNode(cur);
    }
    
    string getMaxKey() {
        if (tail->prev == head) return "";
        return *tail->prev->keys.begin();
    }
    
    string getMinKey() {
        if (head->next == tail) return "";
        return *head->next->keys.begin();
    }
};
