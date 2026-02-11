class Solution {
public:
    int fillCups(vector<int>& amount) {
        int maxi = *max_element(amount.begin(), amount.end());
        int sum = accumulate(amount.begin(), amount.end(), 0);

        // Minimum time must satisfy both constraints
        return max(maxi, (sum + 1) / 2);
    }
};
