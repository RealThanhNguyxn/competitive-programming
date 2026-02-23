#pragma GCC optimize("O3", "unroll-loops")

class Solution {
public:
    bool hasAllCodes(const string& s, int k) {
        const int n = (int)s.size();
        if (k > n) return false;

        const uint32_t need = 1u << k;
        if ((uint32_t)(n - k + 1) < need) return false;

        static unsigned char seen[1 << 20];
        memset(seen, 0, need); // chỉ clear đúng 2^k bytes

        const uint32_t mask = need - 1;
        uint32_t h = 0, remain = need;

        const char* p = s.data();

        for (int i = 0; i < k - 1; ++i) {
            h = (h << 1) | (uint32_t)(p[i] & 1);
        }

        for (int i = k - 1; i < n; ++i) {
            h = ((h << 1) & mask) | (uint32_t)(p[i] & 1);
            if (!seen[h]) {
                seen[h] = 1;
                if (--remain == 0) return true;
            }
        }
        return false;
    }
};
