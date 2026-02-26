class Solution {
public:
    string licenseKeyFormatting(string s, int k) {
        string result;
        int count = 0;
        
        for (int i = s.size() - 1; i >= 0; --i) {
            char c = s[i];
            if (c == '-') continue;
            
            if (isalpha(c)) {
                c = toupper(c);
            }
            result.push_back(c);
            count++;
            
            if (count == k) {
                result.push_back('-');
                count = 0;
            }
        }
        
        // Remove trailing '-'
        if (!result.empty() && result.back() == '-') {
            result.pop_back();
        }
        
        // Reverse back
        reverse(result.begin(), result.end());
        
        return result;
    }
};
