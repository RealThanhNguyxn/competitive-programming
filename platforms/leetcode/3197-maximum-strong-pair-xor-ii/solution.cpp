const int maxn = 1e6 + 5;

class Solution {
public:

    int ch[maxn][2];
    int cnt[maxn];
    int sz = 0;

    void insert(int x) {
        int r = 0;
        for (int i = 19; i >= 0; -- i) {
            int c = (x >> i) & 1;
            if (!ch[r][c]) {
                ch[r][c] = ++ sz;
                ch[sz][0] = ch[sz][1] = 0;
            }
            r = ch[r][c];
            cnt[r] ++;
        }
    }

    void remove(int x) {
        int r = 0;
        for (int i = 19; i >= 0; -- i) {
            int c = (x >> i) & 1;
            r = ch[r][c];
            cnt[r] --;
        }
    }

    int query(int x) {
        int r = 0;
        int ans = x;
        for (int i = 19; i >= 0; -- i) {
            int c = (x >> i) & 1;
            if (ch[r][!c] && cnt[ch[r][!c]]) {
                ans ^= ((!c) << i);
                r = ch[r][!c];
            } else {
                ans ^= (c << i);
                r = ch[r][c];
            }
        }
        return ans;
    }

    int maximumStrongPairXor(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        sz = 0;
        ch[0][0] = ch[0][1] = 0;
        memset(cnt, 0, sizeof cnt);
        int l = 0;
        int ans = 0;
        for (int r = 0; r < nums.size(); ++ r) {
            insert(nums[r]);
            while (l < r && nums[l] <= (nums[r] - 1) / 2) remove(nums[l ++]);
            ans = max(ans, query(nums[r]));
            // cout << nums[r] << " " << query(nums[r]) << " [" << l << ", " << r << "]" << endl;
        }
        return ans;
    }
};
