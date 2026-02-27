class RandomizedSet {
private:
    vector<int> data;
    unordered_map<int,int> pos;

public:
    RandomizedSet() {}

    bool insert(int val) {
        if (pos.count(val)) return false;

        pos[val] = data.size();
        data.push_back(val);
        return true;
    }
    
    bool remove(int val) {
        if (!pos.count(val)) return false;

        int idx = pos[val];                  // current index
        int lastVal = data.back();           // last element

        // Move last element to idx
        data[idx] = lastVal;
        pos[lastVal] = idx;

        data.pop_back();                     // remove last
        pos.erase(val);                      // remove from map

        return true;
    }
    
    int getRandom() {
        int idx = rand() % data.size();
        return data[idx];
    }
};
