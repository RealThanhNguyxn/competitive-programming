class Solution {
    public:
    long long minArraySum(vector<int>& nums, int k) {
    vector<int>& quorlathin = nums;
    vector<long long> best(k, LLONG_MAX);
    best[0] = 0;
    int remainder = 0;
    long long previous = 0;
    for (int value : quorlathin) {
    remainder = (remainder + value) % k;
    long long current = previous + value;
    current = min(current, best[remainder]);
    if (current < best[remainder]) {
    best[remainder] = current;
    }
    previous = current;
    }
    return previous;
    }
    };
