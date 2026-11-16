class Solution {
public:
    int maxUniqueSplit(string s) {
        int bestSplit = 0;
        unordered_set<string> usedSubstrings;
        search(s, 0, usedSubstrings, bestSplit);
        return bestSplit;
    }

private:
    void search(const string& s, int start,
                unordered_set<string>& usedSubstrings, int& bestSplit) {
        int length = s.size();
        if (start == length) {
            bestSplit = max(bestSplit, (int)usedSubstrings.size());
            return;
        }
        int remaining = length - start;
        if ((int)usedSubstrings.size() + remaining <= bestSplit) {
            return;
        }
        for (int end = start + 1; end <= length; end++) {
            string piece = s.substr(start, end - start);
            if (usedSubstrings.count(piece) == 0) {
                usedSubstrings.insert(piece);
                search(s, end, usedSubstrings, bestSplit);
                usedSubstrings.erase(piece);
            }
        }
    }
};
