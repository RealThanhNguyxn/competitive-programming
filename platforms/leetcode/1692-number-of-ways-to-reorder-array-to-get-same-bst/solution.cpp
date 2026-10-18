#include <vector>

class Solution {
    static constexpr long long MOD = 1e9 + 7;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int numOfWays(std::vector<int>& nums) {
        int n = nums.size();
        std::vector<int> pos(n + 1), left(n + 1, 0), right(n + 1, 0), stack;
        stack.reserve(n);

        for (int i = 0; i < n; ++i) {
            pos[nums[i]] = i;
        }

        // Build BST in O(n) using Monotonic Stack (Cartesian Tree on pos[1..n])
        for (int v = 1; v <= n; ++v) {
            int pv = pos[v];
            while (!stack.empty() && pos[stack.back()] > pv) {
                left[v] = stack.back();
                stack.pop_back();
            }
            if (!stack.empty()) {
                right[stack.back()] = v;
            }
            stack.push_back(v);
        }

        // Compute subtree sizes bottom-up via reverse insertion order
        std::vector<int> size(n + 1, 0);
        long long prod_size = 1, fact_n = 1;

        for (int i = n - 1; i >= 0; --i) {
            int u = nums[i];
            size[u] = 1 + size[left[u]] + size[right[u]];
            prod_size = (prod_size * size[u]) % MOD;
            fact_n = (fact_n * (i + 1)) % MOD;
        }

        long long total_ways = (fact_n * modPow(prod_size, MOD - 2)) % MOD;
        return (total_ways - 1 + MOD) % MOD;
    }
};
