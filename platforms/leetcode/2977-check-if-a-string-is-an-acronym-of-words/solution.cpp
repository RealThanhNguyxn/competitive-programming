class Solution {
    public:
    bool isAcronym(vector<string>& words, string s) {
    if (words.size() != s.size()) {
    return false;
    }
    for (int index = 0; index < int(words.size()); ++index) {
    if (words[index][0] != s[index]) {
    return false;
    }
    }
    return true;
    }
    };
