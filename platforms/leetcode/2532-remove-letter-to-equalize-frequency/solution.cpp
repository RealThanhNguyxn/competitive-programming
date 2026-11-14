class Solution {
public:
    bool equalFrequency(string word) {
        unordered_map<char, int> mp;
        for(char c : word)
            mp[c]++;
        
        unordered_map<int, int> revMp;
        for(auto &x : mp)
            revMp[x.second]++;
        
        // More than 2 different frequencies → impossible
        if(revMp.size() > 2)
            return false;
        
        // Only one frequency
        if(revMp.size() == 1){
            auto it = revMp.begin();
            int freq = it->first;
            int count = it->second;
            // either all freq = 1 OR only one char
            return (freq == 1 || count == 1);
        }
        
        // Exactly two frequencies
        auto it1 = revMp.begin();
        auto it2 = next(it1);
        int f1 = it1->first, c1 = it1->second;
        int f2 = it2->first, c2 = it2->second;
        
        // Ensure f1 < f2
        if(f1 > f2){
            swap(f1,f2);
            swap(c1,c2);
        }
        
        // Case: one char has freq 1
        if(f1 == 1 && c1 == 1)
            return true;
        
        // Case: difference is 1 and high freq occurs once
        if(f2 - f1 == 1 && c2 == 1)
            return true;
        
        return false;
    }
};
