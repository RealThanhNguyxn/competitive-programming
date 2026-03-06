using namespace std;

class Solution {
public:
    long long countStableSubarrays(vector<int>& capacity) {
        int n = capacity.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++)
            pre[i+1] = pre[i] + capacity[i];

        long long ans = 0;
        map<pair<long long, long long>, long long> mp;
        
        vector<pair<long long, long long>> pending; // store keys to add next round

        for (int i = 0; i < n; i++) {
            long long val = capacity[i];
            long long sum = pre[i];
            
    // 1. Count stable subarrays ending at i
            pair<long long, long long> p = {val, sum};
            if (mp.find(p) != mp.end())
                ans += mp[p];

    // 2. Add previous pending keys to mp
            for (auto& key : pending)
                mp[key]++;
            pending.clear();

    // 3. Queue current index as potential l for future r
            pair<long long, long long> addp = {val, pre[i + 1] + val};
            pending.push_back(addp);
        }

        return ans;
    }
};
