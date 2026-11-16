class Solution {
public:
    vector<int> getAverages(vector<int>& nums, int k) {
        int size = nums.size();
        vector<int> answer(size, -1);
        long long windowSize = 2LL * k + 1;
        if (windowSize > size) {
            return answer;
        }
        long long windowSum = 0;
        for (int index = 0; index < size; index++) {
            windowSum += nums[index];
            if (index >= 2 * k) {
                answer[index - k] = (int)(windowSum / windowSize);
                windowSum -= nums[index - 2 * k];
            }
        }
        return answer;
    }
};
