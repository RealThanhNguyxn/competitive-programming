class Solution {
public:
    int repeatedStringMatch(string a, string b) {
        int n = a.size(), m = b.size();
        
        // Build repeated string until length >= m
        string s;
        int count = 0;
        while (s.size() < m) {
            s += a;
            count++;
        }
        
        // Check current + one extra repeat
        if (s.find(b) != string::npos) return count;
        if ((s + a).find(b) != string::npos) return count + 1;
        
        return -1;
    }
};
