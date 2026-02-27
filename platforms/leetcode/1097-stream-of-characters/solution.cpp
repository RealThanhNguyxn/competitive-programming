class StreamChecker {
private:
    struct Trie {
        Trie* next[26];
        bool end;
        Trie() {
            end = false;
            memset(next, 0, sizeof(next));
        }
    };
    
    Trie* root;
    string stream;
    int maxLen;

public:
    StreamChecker(vector<string>& words) {
        root = new Trie();
        maxLen = 0;
        
        for (auto &w : words) {
            Trie* cur = root;
            maxLen = max(maxLen, (int)w.size());
            
            for (int i = w.size() - 1; i >= 0; --i) {
                int c = w[i] - 'a';
                if (!cur->next[c])
                    cur->next[c] = new Trie();
                cur = cur->next[c];
            }
            cur->end = true;
        }
    }
    
    bool query(char letter) {
        stream.push_back(letter);
        
        if (stream.size() > maxLen)
            stream.erase(stream.begin());
        
        Trie* cur = root;
        
        for (int i = stream.size() - 1; i >= 0; --i) {
            int c = stream[i] - 'a';
            if (!cur->next[c])
                return false;
            
            cur = cur->next[c];
            if (cur->end)
                return true;
        }
        
        return false;
    }
};
