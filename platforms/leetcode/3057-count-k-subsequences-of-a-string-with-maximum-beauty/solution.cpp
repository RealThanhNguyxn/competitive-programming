static constexpr int MOD = 1e9 + 7;
class Solution {
public:
    int countKSubsequencesWithMaxBeauty(string s, int k) {
        vector<int> freq(26 , 0);
        for(int i = 0, n = s.length(); i < n; ++i) ++freq[s[i] - 'a'];
        vector<int> v;
        for(int i = 0; i < 26; ++i){
            if(freq[i]) v.push_back(freq[i]);
        }
        if(v.size() < k) return 0;
        sort(v.begin() , v.end() , greater<int>());
        int threshold = v[k - 1];
        int cnt = 0, greater = 0;
        for(int i = 0, m = v.size(); i < m; ++i){
            if(v[i] == threshold) ++cnt;
            if(v[i] > threshold) ++greater;
        }
        int need = k - greater;
        long long res = 1;
        for(int i = 0; i < need; ++i) res = res * (cnt - i) / (i + 1);
        for(int i = 0; i < k; ++i) res = (res * v[i]) % MOD;
        return res;
    }
};
