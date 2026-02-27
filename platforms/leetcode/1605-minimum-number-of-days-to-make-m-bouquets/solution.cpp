class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        long long need = (long long)m * k;
        if (need > bloomDay.size()) return -1;  // not enough flowers

        int left = *min_element(bloomDay.begin(), bloomDay.end());
        int right = *max_element(bloomDay.begin(), bloomDay.end());

        auto canMake = [&](int days){
            int bouquets = 0, count = 0;
            for (int d : bloomDay) {
                if (d <= days) {
                    count++;
                    if (count == k) {
                        bouquets++;
                        count = 0;
                    }
                } else {
                    count = 0;
                }
            }
            return bouquets >= m;
        };

        int answer = -1;
        while (left <= right) {
            int mid = left + (right - left)/2;
            if (canMake(mid)) {
                answer = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        return answer;
    }
};
