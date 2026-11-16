class Solution {
public:
    int maximumRemovals(string s, string p, vector<int>& removable) {
        int low = 0;
        int high = removable.size();
        while (low < high) {
            int middle = low + (high - low + 1) / 2;
            if (isSubsequenceAfterRemovals(s, p, removable, middle)) {
                low = middle;
            } else {
                high = middle - 1;
            }
        }
        return low;
    }

private:
    bool isSubsequenceAfterRemovals(const string& source, const string& pattern,
                                    const vector<int>& removable,
                                    int removals) {
        vector<bool> removed(source.size(), false);
        for (int i = 0; i < removals; i++) {
            removed[removable[i]] = true;
        }
        int patternIndex = 0;
        for (int i = 0;
             i < (int)source.size() && patternIndex < (int)pattern.size();
             i++) {
            if (!removed[i] && source[i] == pattern[patternIndex]) {
                patternIndex++;
            }
        }
        return patternIndex == (int)pattern.size();
    }
};
