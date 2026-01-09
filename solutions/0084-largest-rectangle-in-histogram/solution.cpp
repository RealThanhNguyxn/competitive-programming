#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = (int)heights.size();
        vector<int> h = heights;
        h.push_back(0); // sentinel to flush stack

        vector<int> st; // indices, heights increasing
        st.reserve(n + 1);

        long long best = 0;

        for (int i = 0; i < (int)h.size(); i++) {
            while (!st.empty() && h[st.back()] > h[i]) {
                int height = h[st.back()];
                st.pop_back();
                int leftLessIdx = st.empty() ? -1 : st.back();
                long long width = i - leftLessIdx - 1;
                best = max(best, (long long)height * width);
            }
            st.push_back(i);
        }

        return (int)best;
    }
};

