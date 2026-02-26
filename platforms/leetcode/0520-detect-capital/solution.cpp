class Solution {
public:
    bool detectCapitalUse(string word) {
        int n = word.size();
        int countUpper = 0;
        
        for (char c : word) {
            if (isupper(c)) countUpper++;
        }
        
        // Case 1: All uppercase
        if (countUpper == n) return true;
        
        // Case 2: All lowercase
        if (countUpper == 0) return true;
        
        // Case 3: Only first is uppercase
        if (countUpper == 1 && isupper(word[0])) return true;
        
        return false;
    }
};
