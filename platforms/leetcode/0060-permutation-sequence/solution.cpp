class Solution {
public:
    string getPermutation(int n, int k) {
        // Prepare factorials up to n
        vector<int> fact(n + 1, 1);
        for (int i = 2; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }
        
        // List of available numbers
        vector<int> nums;
        for (int i = 1; i <= n; i++) {
            nums.push_back(i);
        }
        
        // Convert k to 0-indexed
        k--;  
        
        string ans = "";
        for (int i = n - 1; i >= 0; i--) {
            int index = k / fact[i];  // determines which number to use at this position
            k %= fact[i];             // reduce k inside the current block
            ans += to_string(nums[index]);
            nums.erase(nums.begin() + index); // remove used digit
        }
        
        return ans;
    }
};
