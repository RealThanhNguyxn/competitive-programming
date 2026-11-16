class Solution {
public:
    string minimizeStringValue(string s) {
        vector<int> frequency(26, 0);
        int questionCount = 0;
        for (char ch : s) {
            if (ch == '?') {
                questionCount++;
            } else {
                frequency[ch - 'a']++;
            }
        }
        using LetterCount = pair<int, char>;
        priority_queue<LetterCount, vector<LetterCount>, greater<LetterCount>>
            heap;
        for (int letter = 0; letter < 26; letter++) {
            heap.push({frequency[letter], (char)('a' + letter)});
        }
        vector<char> replacements;
        for (int i = 0; i < questionCount; i++) {
            auto [count, letter] = heap.top();
            heap.pop();
            replacements.push_back(letter);
            heap.push({count + 1, letter});
        }
        sort(replacements.begin(), replacements.end());
        int replacementIndex = 0;
        for (char& ch : s) {
            if (ch == '?') {
                ch = replacements[replacementIndex++];
            }
        }
        return s;
    }
};
