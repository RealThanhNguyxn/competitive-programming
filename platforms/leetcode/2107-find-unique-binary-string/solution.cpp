class Solution {
public:
    string findDifferentBinaryString(vector<string>& nums) {
        string ans = "";
        for (int i = 0; i < nums.size(); i++) {
            // Lấy phần tử đường chéo và đảo ngược nó
            ans += (nums[i][i] == '0' ? '1' : '0');
        }
        return ans;
    }
};
