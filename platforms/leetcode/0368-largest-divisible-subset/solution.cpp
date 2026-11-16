class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int size = nums.size();
        vector<int> longestLength(size, 1);
        vector<int> previousIndex(size, -1);
        int bestIndex = 0;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] % nums[j] == 0 &&
                    longestLength[j] + 1 > longestLength[i]) {
                    longestLength[i] = longestLength[j] + 1;
                    previousIndex[i] = j;
                }
            }
            if (longestLength[i] > longestLength[bestIndex]) {
                bestIndex = i;
            }
        }
        vector<int> answer;
        for (int index = bestIndex; index != -1; index = previousIndex[index]) {
            answer.push_back(nums[index]);
        }
        reverse(answer.begin(), answer.end());
        return answer;
    }
};
