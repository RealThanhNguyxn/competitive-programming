class Solution {
public:
    int subarrayBitwiseORs(vector<int>& arr) {
        unordered_set<int> allResults;
        vector<int> previous;
        for (int value : arr) {
            vector<int> current;
            current.push_back(value);
            for (int previousValue : previous) {
                int combined = value | previousValue;
                if (combined != current.back()) {
                    current.push_back(combined);
                }
            }
            previous = current;
            allResults.insert(current.begin(), current.end());
        }
        return allResults.size();
    }
};
