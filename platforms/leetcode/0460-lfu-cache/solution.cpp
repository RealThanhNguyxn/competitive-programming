class LFUCache {
private:
    int capacity, minFreq;
    unordered_map<int, int> keyToValue;            // key -> value
    unordered_map<int, int> keyToFreq;             // key -> frequency
    unordered_map<int, list<int>> freqToKeys;      // freq -> list of keys
    unordered_map<int, list<int>::iterator> keyToIter;  // key -> iterator in freq list

public:
    LFUCache(int capacity) {
        this->capacity = capacity;
        minFreq = 0;
    }
    
    int get(int key) {
        if (capacity == 0 || keyToValue.find(key) == keyToValue.end())
            return -1;

        int freq = keyToFreq[key];
        auto it = keyToIter[key];
        
        // Remove key from current freq list
        freqToKeys[freq].erase(it);
        
        // If this was the only key at minFreq, increase minFreq
        if (freqToKeys[freq].empty()) {
            freqToKeys.erase(freq);
            if (minFreq == freq)
                minFreq++;
        }

        // Insert key into next freq
        freqToKeys[freq + 1].push_front(key);
        keyToFreq[key] = freq + 1;
        keyToIter[key] = freqToKeys[freq + 1].begin();
        
        return keyToValue[key];
    }
    
    void put(int key, int value) {
        if (capacity == 0)
            return;

        // If key already exists, update value and frequency
        if (keyToValue.find(key) != keyToValue.end()) {
            keyToValue[key] = value;
            get(key);  // Increase frequency
            return;
        }

        // If cache is full, evict least frequent, least recently used
        if ((int)keyToValue.size() == capacity) {
            int keyToRemove = freqToKeys[minFreq].back();
            freqToKeys[minFreq].pop_back();
            
            if (freqToKeys[minFreq].empty())
                freqToKeys.erase(minFreq);
            
            keyToValue.erase(keyToRemove);
            keyToFreq.erase(keyToRemove);
            keyToIter.erase(keyToRemove);
        }
        
        // Insert new key with frequency 1
        keyToValue[key] = value;
        keyToFreq[key] = 1;
        freqToKeys[1].push_front(key);
        keyToIter[key] = freqToKeys[1].begin();
        minFreq = 1;
    }
};
