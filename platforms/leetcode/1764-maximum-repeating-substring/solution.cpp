class Solution {
public:
    int maxRepeating(string sequence, string word) {
        int ans = 0;
        string temp = "";
        
        // Keep appending word until too long
        while (temp.size() + word.size() <= sequence.size()) {
            temp += word;
            if (sequence.find(temp) != string::npos) {
                ans++;
            } else {
                break;
            }
        }
        return ans;
    }
};
