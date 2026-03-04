#include <vector>

class Solution {
public:
    std::vector<int> canSeePersonsCount(std::vector<int>& heights) {
        int n = heights.size();
        std::vector<int> ans(n, 0);
        
        // Sử dụng vector làm stack để tối ưu tốc độ và bộ nhớ
        std::vector<int> st;
        st.reserve(n); // Cấp phát trước bộ nhớ để tránh re-allocation
        
        for (int i = n - 1; i >= 0; --i) {
            // Đếm những người thấp hơn mà người thứ i có thể thấy
            while (!st.empty() && heights[i] > st.back()) {
                ans[i]++;
                st.pop_back();
            }
            
            // Nếu vẫn còn người trong stack, đó là người cao hơn đầu tiên chặn tầm nhìn
            if (!st.empty()) {
                ans[i]++;
            }
            
            // Thêm người hiện tại vào stack
            st.push_back(heights[i]);
        }
        
        return ans;
    }
};
