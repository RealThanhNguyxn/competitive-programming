
class LRUCache : public Cache {
public:
    // Constructor to initialize capacity
    LRUCache(int capacity) {
        cp = capacity;
        head = NULL;
        tail = NULL;
    }
    
    void set(int key, int value) override {
        // If the key already exists, update its value and move it to the head
        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];
            node->value = value;
            
            // Move the accessed node to the head of the list
            if (node != head) {
                if (node == tail) {
                    tail = tail->prev;
                    tail->next = NULL;
                } else {
                    node->prev->next = node->next;
                    node->next->prev = node->prev;
                }
                node->next = head;
                node->prev = NULL;
                head->prev = node;
                head = node;
            }
        } else {
            // If the key doesn't exist, create a new Node
            Node* newNode = new Node(NULL, head, key, value);
            if (head != NULL) {
                head->prev = newNode;
            }
            head = newNode;
            if (tail == NULL) {
                tail = head;
            }
            mp[key] = newNode; // Add to map
            
            // If we exceed capacity, remove the least recently used item (the tail)
            if (mp.size() > cp) {
                Node* oldTail = tail;
                tail = tail->prev;
                tail->next = NULL;
                mp.erase(oldTail->key); // Remove from map
                delete oldTail;         // Free memory
            }
        }
    }
    
    int get(int key) override {
        // If the key is found, move it to the head and return its value
        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];
            
            // Move to head if it's not already the head
            if (node != head) {
                if (node == tail) {
                    tail = tail->prev;
                    tail->next = NULL;
                } else {
                    node->prev->next = node->next;
                    node->next->prev = node->prev;
                }
                node->next = head;
                node->prev = NULL;
                head->prev = node;
                head = node;
            }
            return node->value;
        }
        
        // Return -1 if the key doesn't exist in the cache
        return -1;
    }
};
