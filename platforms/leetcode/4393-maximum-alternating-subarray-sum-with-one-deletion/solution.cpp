
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        const long long NEG = LLONG_MIN / 4;

        long long odd0 = NEG, even0 = NEG;
        long long odd1 = NEG, even1 = NEG;
        long long ans = NEG;

        for (int x : nums) {
            long long noOdd = max((long long)x, even0 + x);
            long long noEven = odd0 - x;

            long long delOdd = max(even1 + x, odd0);
            long long delEven = max(odd1 - x, even0);

            odd0 = noOdd;
            even0 = noEven;
            odd1 = delOdd;
            even1 = delEven;

            ans = max({ans, odd0, even0, odd1, even1});
        }

        return ans;
    }
};

