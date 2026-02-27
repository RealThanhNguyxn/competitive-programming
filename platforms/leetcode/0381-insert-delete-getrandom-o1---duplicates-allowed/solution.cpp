class RandomizedCollection {
private:
    vector<int> data;
    unordered_map<int, unordered_set<int>> pos;
    
public:
    RandomizedCollection() {}
    
    bool insert(int val) {
        bool alreadyExists = pos.count(val) && !pos[val].empty();
        
        pos[val].insert(data.size());
        data.push_back(val);
        
        return !alreadyExists;
    }
    
    bool remove(int val) {
        if (!pos.count(val) || pos[val].empty())
            return false;
        
        // Get an index where val exists
        int idx = *pos[val].begin();
        
        // Move last element to idx (if not the same)
        int lastVal = data.back();
        data[idx] = lastVal;
        
        // Update the positions
        pos[val].erase(idx);
        pos[lastVal].insert(idx);
        pos[lastVal].erase(data.size() - 1);
        
        // Remove last element
        data.pop_back();
        
        return true;
    }
    
    int getRandom() {
        int idx = rand() % data.size();
        return data[idx];
    }
};
