#include <unordered_map>
#include <list>

using namespace std;

class LFUCache {
    int capacity;
    int min_freq;
    // key -> {value, freq}
    unordered_map<int, pair<int, int>> key_to_val_freq; 
    // freq -> danh sách các keys
    unordered_map<int, list<int>> freq_to_keys; 
    // key -> vị trí (iterator) của key trong list để xóa O(1)
    unordered_map<int, list<int>::iterator> key_to_iter; 

public:
    LFUCache(int capacity) {
        this->capacity = capacity;
        min_freq = 0;
    }
    
    int get(int key) {
        if (key_to_val_freq.find(key) == key_to_val_freq.end()) {
            return -1;
        }
        
        int freq = key_to_val_freq[key].second;
        // Xóa key khỏi tần suất hiện tại
        freq_to_keys[freq].erase(key_to_iter[key]);
        
        // Tăng tần suất và thêm vào list mới
        key_to_val_freq[key].second++;
        freq_to_keys[freq + 1].push_back(key);
        key_to_iter[key] = --freq_to_keys[freq + 1].end();
        
        // Cập nhật min_freq nếu danh sách min_freq cũ đã trống
        if (freq_to_keys[min_freq].empty()) {
            min_freq++;
        }
        
        return key_to_val_freq[key].first;
    }
    
    void put(int key, int value) {
        if (capacity == 0) return;
        
        // Nếu key đã tồn tại, cập nhật giá trị và tần suất qua hàm get
        if (get(key) != -1) {
            key_to_val_freq[key].first = value;
            return;
        }
        
        // Nếu cache đầy, xóa phần tử ít dùng nhất (và cũ nhất)
        if (key_to_val_freq.size() == capacity) {
            int evict_key = freq_to_keys[min_freq].front();
            freq_to_keys[min_freq].pop_front();
            key_to_val_freq.erase(evict_key);
            key_to_iter.erase(evict_key);
        }
        
        // Thêm key mới vào với tần suất là 1
        key_to_val_freq[key] = {value, 1};
        freq_to_keys[1].push_back(key);
        key_to_iter[key] = --freq_to_keys[1].end();
        min_freq = 1;
    }
};
