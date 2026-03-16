#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int countSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        int pos = 0;
        
        // Tìm vị trí của k
        for (int i = 0; i < n; ++i) {
            if (nums[i] == k) {
                pos = i;
                break;
            }
        }
        
        unordered_map<int, int> left_counts;
        int current_sum = 0;
        
        // Duyệt sang trái từ pos, tính prefix sum
        for (int i = pos; i >= 0; --i) {
            if (nums[i] > k) current_sum += 1;
            else if (nums[i] < k) current_sum -= 1;
            left_counts[current_sum]++;
        }
        
        int result = 0;
        current_sum = 0;
        
        // Duyệt sang phải từ pos
        for (int i = pos; i < n; ++i) {
            if (nums[i] > k) current_sum += 1;
            else if (nums[i] < k) current_sum -= 1;
            
            // Tìm số lượng mảng con thỏa mãn left_sum + right_sum = 0 hoặc 1
            // Suy ra left_sum cần tìm là (0 - current_sum) hoặc (1 - current_sum)
            result += left_counts[0 - current_sum];
            result += left_counts[1 - current_sum];
        }
        
        return result;
    }
};
