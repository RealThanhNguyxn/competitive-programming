class Solution {
public:
    int numDifferentIntegers(string word) {
        unordered_set<string> differentIntegers;
        int length = word.size();
        int index = 0;
        while (index < length) {
            if (!isdigit(word[index])) {
                index++;
                continue;
            }
            int start = index;
            while (index < length && isdigit(word[index])) {
                index++;
            }
            int numberStart = start;
            while (numberStart < index - 1 && word[numberStart] == '0') {
                numberStart++;
            }
            differentIntegers.insert(
                word.substr(numberStart, index - numberStart));
        }
        return differentIntegers.size();
    }
};
